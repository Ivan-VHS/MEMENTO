#include "memento/rift.h"

#include <QApplication>
#include <QByteArray>
#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QDir>
#include <QFileInfo>
#include <QFont>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMessageBox>
#include <QKeySequence>
#include <QShortcut>
#include <QPushButton>
#include <QStandardPaths>
#include <QStatusBar>
#include <QTemporaryDir>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>
#include <QStringList>
#include <QUuid>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
#include <utility>

namespace {

constexpr std::uint64_t kWeekMs = 7ULL * 24ULL * 60ULL * 60ULL * 1000ULL;

std::uint64_t now_ms()
{
    const qint64 value = QDateTime::currentMSecsSinceEpoch();
    return value < 0 ? 0u : static_cast<std::uint64_t>(value);
}

QString type_name(std::uint8_t value)
{
    switch (value) {
    case RIFT_TYPE_TASK: return QStringLiteral("Task");
    case RIFT_TYPE_MEMO: return QStringLiteral("Memo");
    case RIFT_TYPE_ALERT: return QStringLiteral("Alert");
    default: return QStringLiteral("Unknown");
    }
}

QString status_name(std::uint8_t value)
{
    switch (value) {
    case RIFT_STATUS_ACTIVE: return QStringLiteral("Active");
    case RIFT_STATUS_ARCHIVED: return QStringLiteral("Archived");
    case RIFT_STATUS_CRYSTALLIZED: return QStringLiteral("Crystallized");
    default: return QStringLiteral("Unknown");
    }
}

bool copy_text(char *target, std::size_t capacity, const QString &value,
               const QString &field, QString *error)
{
    const QByteArray bytes = value.toUtf8();
    if (static_cast<std::size_t>(bytes.size()) >= capacity) {
        if (error != nullptr) {
            *error = QStringLiteral("%1 is longer than its %2-byte UTF-8 field.")
                         .arg(field).arg(static_cast<qulonglong>(capacity - 1u));
        }
        return false;
    }
    std::memset(target, 0, capacity);
    if (!bytes.isEmpty()) {
        std::memcpy(target, bytes.constData(), static_cast<std::size_t>(bytes.size()));
    }
    return true;
}

bool assign_tags(rift_sticker *sticker, const QString &source, QString *error)
{
    const QStringList values = source.split(QLatin1Char(','), Qt::SkipEmptyParts);
    if (values.size() > static_cast<qsizetype>(RIFT_MAX_TAGS)) {
        if (error != nullptr) *error = QStringLiteral("A record supports at most 32 tags.");
        return false;
    }
    std::memset(sticker->tags, 0, sizeof(sticker->tags));
    sticker->tag_count = 0u;
    for (const QString &raw : values) {
        const QString value = raw.trimmed();
        if (value.isEmpty()) continue;
        const std::size_t index = static_cast<std::size_t>(sticker->tag_count);
        if (!copy_text(sticker->tags[index], sizeof(sticker->tags[index]),
                       value, QStringLiteral("Tag"), error)) return false;
        for (std::size_t previous = 0u; previous < index; ++previous) {
            if (std::strcmp(sticker->tags[previous], sticker->tags[index]) == 0) {
                if (error != nullptr) *error = QStringLiteral("Duplicate tags are not allowed.");
                return false;
            }
        }
        ++sticker->tag_count;
    }
    return true;
}

QString sticker_tags(const rift_sticker &sticker)
{
    QStringList values;
    for (std::size_t i = 0u; i < static_cast<std::size_t>(sticker.tag_count); ++i) {
        values.push_back(QString::fromUtf8(sticker.tags[i]));
    }
    return values.join(QStringLiteral(", "));
}

QString store_path()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
        + QStringLiteral("/workspace.mrtf");
}

int self_test()
{
    QTemporaryDir temporary;
    if (!temporary.isValid()) return 1;

    auto source = std::make_unique<rift_workspace>();
    auto loaded = std::make_unique<rift_workspace>();
    rift_workspace_init(source.get());

    rift_sticker item{};
    const QByteArray id = QUuid::createUuid().toString(QUuid::WithoutBraces).toUtf8();
    std::snprintf(item.id, sizeof(item.id), "%s", id.constData());
    std::snprintf(item.title, sizeof(item.title), "%s", "RIFT persistence smoke test");
    std::snprintf(item.body, sizeof(item.body), "%s", "Native desktop API round-trip.");
    item.created_ms = now_ms();
    item.updated_ms = item.created_ms;
    item.mass = 1.0;
    item.priority = 4;
    item.type = static_cast<std::uint8_t>(RIFT_TYPE_TASK);
    item.status = static_cast<std::uint8_t>(RIFT_STATUS_ACTIVE);

    if (rift_workspace_add(source.get(), &item) != RIFT_OK) return 1;
    const QByteArray path = temporary.filePath(QStringLiteral("roundtrip.mrtf")).toUtf8();
    if (rift_workspace_save(path.constData(), source.get()) != RIFT_OK) return 1;
    if (rift_workspace_load(path.constData(), loaded.get()) != RIFT_OK) return 1;
    const rift_sticker *result = rift_workspace_find(loaded.get(), item.id);
    if (result == nullptr || loaded->count != 1u ||
        std::strcmp(result->title, item.title) != 0) return 1;

    std::puts("MEMENTO_SELF_TEST:PASS");
    return 0;
}

class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(QString workspacePath = QString())
        : workspace_(std::make_unique<rift_workspace>()),
          path_(workspacePath.isEmpty() ? store_path() : std::move(workspacePath))
    {
        setWindowTitle(QStringLiteral("MEMENTO · RIFT Workbench"));
        resize(1160, 780);
        setMinimumSize(880, 600);
        rift_workspace_init(workspace_.get());
        load_store();
        build_ui();
        refresh_list();
    }

    bool ui_smoke_check(QString *error) const
    {
        const auto fail = [error](const QString &message) {
            if (error) *error = message;
            return false;
        };
        const auto *search = findChild<QLineEdit *>(QStringLiteral("recordSearch"));
        const auto *list = findChild<QListWidget *>(QStringLiteral("recordList"));
        const auto *save = findChild<QPushButton *>(QStringLiteral("saveRecordButton"));
        const auto *newRecord = findChild<QPushButton *>(QStringLiteral("newRecordButton"));
        const auto *title = findChild<QLineEdit *>(QStringLiteral("recordTitle"));
        const auto *type = findChild<QComboBox *>(QStringLiteral("recordType"));
        const auto *dueEnabled = findChild<QCheckBox *>(QStringLiteral("dueDateEnabled"));
        const auto *dueDate = findChild<QDateTimeEdit *>(QStringLiteral("recordDueDate"));
        if (!search || !list || !save || !newRecord || !title || !type || !dueEnabled || !dueDate)
            return fail(QStringLiteral("A named primary control is missing."));
        if (search->accessibleName().isEmpty() || list->accessibleName().isEmpty()
            || title->accessibleName().isEmpty() || type->accessibleName().isEmpty()
            || dueEnabled->accessibleName().isEmpty() || dueDate->accessibleName().isEmpty())
            return fail(QStringLiteral("Primary input and timeline controls need accessible names."));
        for (const QWidget *control : {static_cast<const QWidget *>(search),
                                       static_cast<const QWidget *>(save),
                                       static_cast<const QWidget *>(newRecord),
                                       static_cast<const QWidget *>(title),
                                       static_cast<const QWidget *>(type),
                                       static_cast<const QWidget *>(dueEnabled),
                                       static_cast<const QWidget *>(dueDate)}) {
            if (control->minimumHeight() < 44)
                return fail(QStringLiteral("Interactive controls must retain 44px minimum targets."));
            if (control->focusPolicy() != Qt::StrongFocus)
                return fail(QStringLiteral("Interactive controls must remain keyboard-focusable."));
        }
        if (!findChild<QShortcut *>(QStringLiteral("newRecordShortcut")) ||
            !findChild<QShortcut *>(QStringLiteral("saveRecordShortcut")) ||
            !findChild<QShortcut *>(QStringLiteral("findRecordShortcut")))
            return fail(QStringLiteral("The New, Save and Find shortcuts are incomplete."));
        return true;
    }

private:
    void load_store()
    {
        if (!QFileInfo::exists(path_)) return;
        const QByteArray path_bytes = path_.toUtf8();
        const rift_result result = rift_workspace_load(path_bytes.constData(), workspace_.get());
        if (result != RIFT_OK) {
            workspace_invalid_ = true;
            QMessageBox::critical(
                this, QStringLiteral("Workspace rejected"),
                QStringLiteral("RIFT could not validate the existing store (%1). "
                               "The file will not be overwritten.")
                    .arg(QString::fromLatin1(rift_result_name(result))));
        }
    }

    void build_ui()
    {
        auto *page = new QWidget(this);
        auto *outer = new QVBoxLayout(page);
        outer->setContentsMargins(18, 16, 18, 16);

        auto *header = new QHBoxLayout();
        auto *brand = new QLabel(QStringLiteral("MEMENTO"), page);
        QFont font = brand->font();
        font.setPointSize(21);
        font.setBold(true);
        brand->setFont(font);
        header->addWidget(brand);
        header->addWidget(new QLabel(QStringLiteral("LOCAL-FIRST · RIFT WORKSPACE"), page));
        header->addStretch(1);
        auto *upcoming = new QPushButton(QStringLiteral("Upcoming"), page);
        upcoming->setObjectName(QStringLiteral("upcomingButton"));
        upcoming->setAccessibleName(QStringLiteral("Show upcoming due records"));
        header->addWidget(upcoming);
        outer->addLayout(header);

        auto *location = new QLabel(QStringLiteral("Local store: %1").arg(path_), page);
        location->setTextInteractionFlags(Qt::TextSelectableByMouse);
        outer->addWidget(location);

        auto *columns = new QHBoxLayout();
        auto *left = new QVBoxLayout();
        left->addWidget(new QLabel(QStringLiteral("RECORDS"), page));
        search_ = new QLineEdit(page);
        search_->setObjectName(QStringLiteral("recordSearch"));
        search_->setPlaceholderText(QStringLiteral("Search title, body or tag…"));
        search_->setAccessibleName(QStringLiteral("Search records"));
        search_->setAccessibleDescription(QStringLiteral("Filter records by title, body or tag. Ctrl+F focuses this field."));
        search_->setMinimumHeight(44);
        search_->setFocusPolicy(Qt::StrongFocus);
        left->addWidget(search_);
        list_ = new QListWidget(page);
        list_->setObjectName(QStringLiteral("recordList"));
        list_->setAccessibleName(QStringLiteral("Record timeline"));
        list_->setAccessibleDescription(QStringLiteral("Select a record to inspect and edit its RIFT fields."));
        list_->setMinimumWidth(330);
        left->addWidget(list_, 1);
        columns->addLayout(left, 1);

        auto *right = new QVBoxLayout();
        auto *form = new QFormLayout();
        title_ = new QLineEdit(page);
        title_->setObjectName(QStringLiteral("recordTitle"));
        title_->setAccessibleName(QStringLiteral("Record title"));
        body_ = new QTextEdit(page);
        body_->setObjectName(QStringLiteral("recordBody"));
        body_->setAccessibleName(QStringLiteral("Record body"));
        body_->setMinimumHeight(170);
        type_ = new QComboBox(page);
        type_->setObjectName(QStringLiteral("recordType"));
        type_->setAccessibleName(QStringLiteral("Record type"));
        type_->addItem(QStringLiteral("Task"), RIFT_TYPE_TASK);
        type_->addItem(QStringLiteral("Memo"), RIFT_TYPE_MEMO);
        type_->addItem(QStringLiteral("Alert"), RIFT_TYPE_ALERT);
        priority_ = new QComboBox(page);
        priority_->setObjectName(QStringLiteral("recordPriority"));
        priority_->setAccessibleName(QStringLiteral("Record priority from zero to ten"));
        for (int i = 0; i <= 10; ++i) priority_->addItem(QString::number(i), i);
        tags_ = new QLineEdit(page);
        tags_->setObjectName(QStringLiteral("recordTags"));
        tags_->setAccessibleName(QStringLiteral("Record tags, separated by commas"));
        due_enabled_ = new QCheckBox(QStringLiteral("Due date"), page);
        due_enabled_->setObjectName(QStringLiteral("dueDateEnabled"));
        due_enabled_->setAccessibleName(QStringLiteral("Enable due date"));
        due_date_ = new QDateTimeEdit(QDateTime::currentDateTime(), page);
        due_date_->setObjectName(QStringLiteral("recordDueDate"));
        due_date_->setAccessibleName(QStringLiteral("Record due date and time"));
        due_date_->setMinimumHeight(44);
        due_date_->setCalendarPopup(true);
        due_date_->setDisplayFormat(QStringLiteral("yyyy-MM-dd HH:mm"));
        form->addRow(QStringLiteral("Title"), title_);
        form->addRow(QStringLiteral("Body"), body_);
        form->addRow(QStringLiteral("Type"), type_);
        form->addRow(QStringLiteral("Priority"), priority_);
        form->addRow(QStringLiteral("Tags"), tags_);
        form->addRow(due_enabled_, due_date_);
        form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        right->addLayout(form);

        auto *buttons = new QHBoxLayout();
        auto *new_record = new QPushButton(QStringLiteral("New"), page);
        new_record->setObjectName(QStringLiteral("newRecordButton"));
        new_record->setAccessibleName(QStringLiteral("Create a new record"));
        auto *save = new QPushButton(QStringLiteral("Save record"), page);
        save->setObjectName(QStringLiteral("saveRecordButton"));
        save->setAccessibleName(QStringLiteral("Save the current record"));
        auto *archive = new QPushButton(QStringLiteral("Archive"), page);
        archive->setAccessibleName(QStringLiteral("Archive the selected record"));
        auto *restore = new QPushButton(QStringLiteral("Reactivate"), page);
        restore->setAccessibleName(QStringLiteral("Reactivate the selected record"));
        auto *crystallize = new QPushButton(QStringLiteral("Crystallize"), page);
        crystallize->setAccessibleName(QStringLiteral("Crystallize the selected record — terminal lifecycle transition"));
        buttons->addWidget(new_record);
        buttons->addWidget(save);
        buttons->addWidget(archive);
        buttons->addWidget(restore);
        buttons->addWidget(crystallize);
        right->addLayout(buttons);
        columns->addLayout(right, 2);
        outer->addLayout(columns, 1);

        status_ = new QLabel(QStringLiteral("Ready · data stays on this device"), page);
        status_->setObjectName(QStringLiteral("workspaceStatus"));
        status_->setAccessibleName(QStringLiteral("Workspace status"));
        outer->addWidget(status_);
        setCentralWidget(page);
        statusBar()->showMessage(QStringLiteral("RIFT v1 · native C11 storage"));

        connect(search_, &QLineEdit::textChanged, this, [this] { refresh_list(); });
        connect(list_, &QListWidget::currentRowChanged,
                this, [this](int) { load_selected(); });
        connect(new_record, &QPushButton::clicked, this, [this] { clear_form(); });
        connect(save, &QPushButton::clicked, this, [this] { save_record(); });
        connect(archive, &QPushButton::clicked, this,
                [this] { change_status(RIFT_STATUS_ARCHIVED); });
        connect(restore, &QPushButton::clicked, this,
                [this] { change_status(RIFT_STATUS_ACTIVE); });
        connect(crystallize, &QPushButton::clicked, this, [this] {
            const auto answer = QMessageBox::question(
                this, QStringLiteral("Crystallize record"),
                QStringLiteral("Crystallization is terminal in the normal lifecycle. Continue?"));
            if (answer == QMessageBox::Yes) change_status(RIFT_STATUS_CRYSTALLIZED);
        });
        connect(upcoming, &QPushButton::clicked, this, [this] { show_upcoming(); });

        for (auto *button : findChildren<QPushButton *>()) {
            button->setMinimumHeight(std::max(button->minimumHeight(), 44));
            button->setFocusPolicy(Qt::StrongFocus);
            if (button->accessibleName().isEmpty()) button->setAccessibleName(button->text());
        }
        for (auto *edit : findChildren<QLineEdit *>()) {
            edit->setMinimumHeight(std::max(edit->minimumHeight(), 44));
            edit->setFocusPolicy(Qt::StrongFocus);
            if (edit->accessibleName().isEmpty()) edit->setAccessibleName(edit->placeholderText());
        }
        for (auto *combo : findChildren<QComboBox *>()) {
            combo->setMinimumHeight(std::max(combo->minimumHeight(), 44));
            combo->setFocusPolicy(Qt::StrongFocus);
            if (combo->accessibleName().isEmpty()) combo->setAccessibleName(combo->currentText());
        }
        for (auto *date : findChildren<QDateTimeEdit *>()) {
            date->setMinimumHeight(std::max(date->minimumHeight(), 44));
            date->setFocusPolicy(Qt::StrongFocus);
        }
        for (auto *check : findChildren<QCheckBox *>()) {
            check->setMinimumHeight(std::max(check->minimumHeight(), 44));
            check->setFocusPolicy(Qt::StrongFocus);
        }
        body_->setFocusPolicy(Qt::StrongFocus);
        list_->setFocusPolicy(Qt::StrongFocus);
        list_->setMinimumHeight(std::max(list_->minimumHeight(), 160));
        const auto addShortcut = [this](const QKeySequence &sequence, const QString &name,
                                        const std::function<void()> &action) {
            auto *shortcut = new QShortcut(sequence, this);
            shortcut->setObjectName(name);
            shortcut->setContext(Qt::WindowShortcut);
            connect(shortcut, &QShortcut::activated, this, action);
        };
        addShortcut(QKeySequence::New, QStringLiteral("newRecordShortcut"), [this] { clear_form(); });
        addShortcut(QKeySequence::Save, QStringLiteral("saveRecordShortcut"), [this] { save_record(); });
        addShortcut(QKeySequence::Find, QStringLiteral("findRecordShortcut"), [this] { search_->setFocus(); search_->selectAll(); });
        addShortcut(QKeySequence(Qt::Key_Escape), QStringLiteral("clearRecordSearchShortcut"), [this] {
            if (!search_->text().isEmpty()) {
                search_->clear();
                search_->setFocus();
            }
        });
        clear_form();
        search_->setFocus(Qt::OtherFocusReason);
    }

    bool persist()
    {
        if (workspace_invalid_) {
            QMessageBox::critical(this, QStringLiteral("Read-only safety guard"),
                QStringLiteral("The existing workspace failed validation and will not be overwritten."));
            return false;
        }
        const QFileInfo info(path_);
        QDir().mkpath(info.absolutePath());
        const QByteArray path_bytes = path_.toUtf8();
        const rift_result result = rift_workspace_save(path_bytes.constData(), workspace_.get());
        if (result != RIFT_OK) {
            QMessageBox::critical(this, QStringLiteral("Save failed"),
                QString::fromLatin1(rift_result_name(result)));
            return false;
        }
        status_->setText(QStringLiteral("Saved locally · workspace revision %1")
                             .arg(static_cast<qulonglong>(workspace_->revision)));
        return true;
    }

    void refresh_list()
    {
        const QString previous = selected_id_;
        list_->clear();
        std::array<const rift_sticker *, RIFT_MAX_RESULTS> results{};
        const rift_query query{nullptr, nullptr, -1, -1, -1, -1};
        const std::size_t count = rift_workspace_query(
            workspace_.get(), &query, results.data(), results.size());
        const QString filter = search_ == nullptr ? QString() : search_->text().trimmed();

        for (std::size_t i = 0u; i < count && i < results.size(); ++i) {
            const rift_sticker *record = results[i];
            if (record == nullptr) continue;
            const QString title = QString::fromUtf8(record->title);
            const QString body = QString::fromUtf8(record->body);
            const QString tags = sticker_tags(*record);
            if (!filter.isEmpty() &&
                !title.contains(filter, Qt::CaseInsensitive) &&
                !body.contains(filter, Qt::CaseInsensitive) &&
                !tags.contains(filter, Qt::CaseInsensitive)) continue;

            auto *item = new QListWidgetItem(
                QStringLiteral("%1 · %2 · P%3\n%4")
                    .arg(type_name(record->type), status_name(record->status))
                    .arg(record->priority).arg(title),
                list_);
            item->setData(Qt::UserRole, QString::fromUtf8(record->id));
            if (QString::fromUtf8(record->id) == previous) list_->setCurrentItem(item);
        }
    }

    void clear_form()
    {
        selected_id_.clear();
        title_->clear();
        body_->clear();
        type_->setCurrentIndex(0);
        priority_->setCurrentIndex(4);
        tags_->clear();
        due_enabled_->setChecked(false);
        due_date_->setDateTime(QDateTime::currentDateTime());
        list_->clearSelection();
        status_->setText(QStringLiteral("New record · fill the fields and save"));
    }

    void load_selected()
    {
        QListWidgetItem *item = list_->currentItem();
        if (item == nullptr) return;
        selected_id_ = item->data(Qt::UserRole).toString();
        const QByteArray id = selected_id_.toUtf8();
        const rift_sticker *record = rift_workspace_find(workspace_.get(), id.constData());
        if (record == nullptr) return;

        title_->setText(QString::fromUtf8(record->title));
        body_->setPlainText(QString::fromUtf8(record->body));
        type_->setCurrentIndex(type_->findData(record->type));
        priority_->setCurrentIndex(priority_->findData(record->priority));
        tags_->setText(sticker_tags(*record));
        due_enabled_->setChecked(record->due_epoch_ms != 0u);
        if (record->due_epoch_ms != 0u) {
            due_date_->setDateTime(QDateTime::fromMSecsSinceEpoch(
                static_cast<qint64>(record->due_epoch_ms)));
        }
        status_->setText(QStringLiteral("%1 · %2 · %3")
            .arg(type_name(record->type), status_name(record->status),
                 QString::fromUtf8(record->id)));
    }

    bool apply_editor(rift_sticker *record)
    {
        QString error;
        if (!copy_text(record->title, sizeof(record->title), title_->text().trimmed(),
                       QStringLiteral("Title"), &error) ||
            !copy_text(record->body, sizeof(record->body), body_->toPlainText(),
                       QStringLiteral("Body"), &error) ||
            !assign_tags(record, tags_->text(), &error)) {
            QMessageBox::warning(this, QStringLiteral("Invalid input"), error);
            return false;
        }
        record->type = static_cast<std::uint8_t>(type_->currentData().toUInt());
        record->priority = priority_->currentData().toInt();
        record->due_epoch_ms = due_enabled_->isChecked()
            ? static_cast<std::uint64_t>(due_date_->dateTime().toMSecsSinceEpoch())
            : 0u;
        record->updated_ms = now_ms();

        const rift_result result = rift_sticker_validate(record);
        if (result != RIFT_OK) {
            QMessageBox::warning(this, QStringLiteral("RIFT validation failed"),
                                 QString::fromLatin1(rift_result_name(result)));
            return false;
        }
        return true;
    }

    void save_record()
    {
        const bool creating = selected_id_.isEmpty();
        rift_sticker record{};
        if (creating) {
            const QByteArray id = QUuid::createUuid().toString(QUuid::WithoutBraces).toUtf8();
            std::memcpy(record.id, id.constData(), static_cast<std::size_t>(id.size()));
            record.created_ms = now_ms();
            record.updated_ms = record.created_ms;
            record.mass = 1.0;
            record.status = static_cast<std::uint8_t>(RIFT_STATUS_ACTIVE);
        } else {
            const QByteArray id = selected_id_.toUtf8();
            const rift_sticker *existing = rift_workspace_find(workspace_.get(), id.constData());
            if (existing == nullptr) {
                QMessageBox::warning(this, QStringLiteral("Record missing"),
                                     QStringLiteral("The selected record no longer exists."));
                return;
            }
            if (existing->status == static_cast<std::uint8_t>(RIFT_STATUS_CRYSTALLIZED)) {
                QMessageBox::information(this, QStringLiteral("Terminal record"),
                    QStringLiteral("Crystallized records cannot be edited."));
                return;
            }
            record = *existing;
        }

        if (!apply_editor(&record)) return;
        const rift_result result = creating
            ? rift_workspace_add(workspace_.get(), &record)
            : rift_workspace_replace(workspace_.get(), &record);
        if (result != RIFT_OK) {
            QMessageBox::warning(this, QStringLiteral("RIFT write rejected"),
                                 QString::fromLatin1(rift_result_name(result)));
            return;
        }
        selected_id_ = QString::fromUtf8(record.id);
        if (persist()) {
            refresh_list();
            load_selected();
        }
    }

    void change_status(rift_status target)
    {
        if (selected_id_.isEmpty()) {
            QMessageBox::information(this, QStringLiteral("Select a record"),
                                     QStringLiteral("Select a record before changing its lifecycle."));
            return;
        }
        const QByteArray id = selected_id_.toUtf8();
        const rift_result result = rift_workspace_transition(
            workspace_.get(), id.constData(), target, now_ms());
        if (result != RIFT_OK) {
            QMessageBox::warning(this, QStringLiteral("Transition rejected"),
                                 QString::fromLatin1(rift_result_name(result)));
            return;
        }
        if (persist()) {
            refresh_list();
            load_selected();
        }
    }

    void show_upcoming()
    {
        std::array<rift_notification, RIFT_MAX_RESULTS> notices{};
        const std::size_t count = rift_workspace_notifications(
            workspace_.get(), now_ms(), kWeekMs, notices.data(), notices.size());
        QStringList lines;
        for (std::size_t i = 0u; i < count && i < notices.size(); ++i) {
            const rift_notification &notice = notices[i];
            const QString due = QDateTime::fromMSecsSinceEpoch(
                static_cast<qint64>(notice.due_epoch_ms)).toLocalTime().toString(Qt::ISODate);
            lines.push_back(QStringLiteral("%1 — %2")
                .arg(QString::fromUtf8(notice.title),
                     notice.overdue != 0u ? QStringLiteral("overdue")
                                          : QStringLiteral("due %1").arg(due)));
        }
        QMessageBox::information(this, QStringLiteral("Upcoming"),
            lines.isEmpty() ? QStringLiteral("No active records due in the next seven days.")
                            : lines.join(QLatin1Char('\n')));
    }

    std::unique_ptr<rift_workspace> workspace_;
    QString path_;
    QString selected_id_;
    bool workspace_invalid_{false};
    QLineEdit *search_{nullptr};
    QListWidget *list_{nullptr};
    QLineEdit *title_{nullptr};
    QTextEdit *body_{nullptr};
    QComboBox *type_{nullptr};
    QComboBox *priority_{nullptr};
    QLineEdit *tags_{nullptr};
    QCheckBox *due_enabled_{nullptr};
    QDateTimeEdit *due_date_{nullptr};
    QLabel *status_{nullptr};
};

int ui_smoke_test()
{
    QTemporaryDir temporary;
    if (!temporary.isValid()) return 1;
    MainWindow window(temporary.filePath(QStringLiteral("ui-smoke.mrtf")));
    window.show();
    QApplication::processEvents();
    QString error;
    if (!window.ui_smoke_check(&error)) {
        std::fprintf(stderr, "MEMENTO_UI_SMOKE: %s\n", error.toUtf8().constData());
        return 2;
    }
    if (!window.isVisible()) return 3;
    std::puts("MEMENTO_UI_SMOKE:PASS");
    return 0;
}

} // namespace

int main(int argc, char **argv)
{
    QApplication application(argc, argv);
    application.setStyleSheet(QStringLiteral(
        "QMainWindow, QWidget { background:#050505; color:#FFFFFF; }"
        "QMenuBar, QMenu, QStatusBar { background:#141414; color:#F5EED6; border-color:#4A4A4A; }"
        "QGroupBox, QListWidget, QTextEdit, QLineEdit, QDateTimeEdit, QComboBox {"
        " background:#141414; color:#FFFFFF; border:1px solid #4A4A4A; border-radius:6px; padding:6px; }"
        "QPushButton { background:#1F1F1F; color:#FFFFFF; border:1px solid #4A4A4A; border-radius:6px; min-height:44px; padding:8px 12px; }"
        "QPushButton:hover { border-color:#FFE600; color:#FFE600; }"
        "QPushButton:pressed { background:#2E2E2E; }"
        "QLineEdit:focus, QTextEdit:focus, QDateTimeEdit:focus, QComboBox:focus, QPushButton:focus, QCheckBox:focus { border:2px solid #F7FF00; }"
        "QListWidget::item:selected { background:#2E2E2E; color:#FFE600; }"
        "QScrollBar:vertical { background:#141414; width:11px; margin:2px; }"
        "QScrollBar::handle:vertical { background:#4A4A4A; min-height:24px; border-radius:5px; }"
    ));
    QCoreApplication::setOrganizationName(QStringLiteral("Ivan-VHS"));
    QCoreApplication::setApplicationName(QStringLiteral("MEMENTO"));
    if (application.arguments().contains(QStringLiteral("--self-test"))) {
        return self_test();
    }
    if (application.arguments().contains(QStringLiteral("--ui-smoke-test"))) {
        return ui_smoke_test();
    }
    MainWindow window;
    window.show();
    return application.exec();
}
