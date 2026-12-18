#include "memento/rift.h"

#include <QApplication>
#include <QByteArray>
#include <QCheckBox>
#include <QClipboard>
#include <QDesktopServices>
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
#include <QPushButton>
#include <QStandardPaths>
#include <QStatusBar>
#include <QTemporaryDir>
#include <QUrl>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>
#include <QStringList>
#include <QUuid>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>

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
    MainWindow()
        : workspace_(std::make_unique<rift_workspace>()),
          path_(store_path())
    {
        setWindowTitle(QStringLiteral("MEMENTO · RIFT Workbench"));
        resize(1160, 780);
        setMinimumSize(880, 600);
        rift_workspace_init(workspace_.get());
        load_store();
        build_ui();
        refresh_list();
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
        header->addWidget(upcoming);
        outer->addLayout(header);

        auto *location = new QLabel(QStringLiteral("Local store: %1").arg(path_), page);
        location->setTextInteractionFlags(Qt::TextSelectableByMouse);
        outer->addWidget(location);

        auto *columns = new QHBoxLayout();
        auto *left = new QVBoxLayout();
        left->addWidget(new QLabel(QStringLiteral("RECORDS"), page));
        search_ = new QLineEdit(page);
        search_->setPlaceholderText(QStringLiteral("Search title, body or tag…"));
        left->addWidget(search_);
        list_ = new QListWidget(page);
        list_->setMinimumWidth(330);
        left->addWidget(list_, 1);
        columns->addLayout(left, 1);

        auto *right = new QVBoxLayout();
        auto *form = new QFormLayout();
        title_ = new QLineEdit(page);
        body_ = new QTextEdit(page);
        body_->setMinimumHeight(170);
        type_ = new QComboBox(page);
        type_->addItem(QStringLiteral("Task"), RIFT_TYPE_TASK);
        type_->addItem(QStringLiteral("Memo"), RIFT_TYPE_MEMO);
        type_->addItem(QStringLiteral("Alert"), RIFT_TYPE_ALERT);
        priority_ = new QComboBox(page);
        for (int i = 0; i <= 10; ++i) priority_->addItem(QString::number(i), i);
        tags_ = new QLineEdit(page);
        due_enabled_ = new QCheckBox(QStringLiteral("Due date"), page);
        due_date_ = new QDateTimeEdit(QDateTime::currentDateTime(), page);
        due_date_->setCalendarPopup(true);
        due_date_->setDisplayFormat(QStringLiteral("yyyy-MM-dd HH:mm"));
        form->addRow(QStringLiteral("Title"), title_);
        form->addRow(QStringLiteral("Body"), body_);
        form->addRow(QStringLiteral("Type"), type_);
        form->addRow(QStringLiteral("Priority"), priority_);
        form->addRow(QStringLiteral("Tags"), tags_);
        form->addRow(due_enabled_, due_date_);
        right->addLayout(form);

        auto *buttons = new QHBoxLayout();
        button_layout_ = buttons;
        auto *new_record = new QPushButton(QStringLiteral("New"), page);
        auto *archive = new QPushButton(QStringLiteral("Archive"), page);
        auto *restore = new QPushButton(QStringLiteral("Reactivate"), page);
        auto *crystallize = new QPushButton(QStringLiteral("Crystallize"), page);
        buttons->addWidget(new_record);
        buttons->addWidget(archive);
        buttons->addWidget(restore);
        buttons->addWidget(crystallize);
        right->addLayout(buttons);

        auto *utility = new QGridLayout();
        auto *refresh = new QPushButton(QStringLiteral("Refresh list"), page);
        auto *clear_search = new QPushButton(QStringLiteral("Clear search"), page);
        auto *copy_id = new QPushButton(QStringLiteral("Copy ID"), page);
        auto *copy_record = new QPushButton(QStringLiteral("Copy record"), page);
        auto *duplicate = new QPushButton(QStringLiteral("Duplicate"), page);
        auto *open_folder = new QPushButton(QStringLiteral("Open store folder"), page);
        utility->addWidget(refresh, 0, 0);
        utility->addWidget(clear_search, 0, 1);
        utility->addWidget(copy_id, 0, 2);
        utility->addWidget(copy_record, 1, 0);
        utility->addWidget(duplicate, 1, 1);
        utility->addWidget(open_folder, 1, 2);
        right->addLayout(utility);

        columns->addLayout(right, 2);
        outer->addLayout(columns, 1);

        status_ = new QLabel(QStringLiteral("Ready · data stays on this device"), page);
        outer->addWidget(status_);
        setCentralWidget(page);
        statusBar()->showMessage(QStringLiteral("RIFT v1 · native C11 storage"));

        connect(search_, &QLineEdit::textChanged, this, [this] { refresh_list(); });
        connect(list_, &QListWidget::currentRowChanged,
                this, [this](int) { load_selected(); });
        connect(new_record, &QPushButton::clicked, this, [this] { clear_form(); });
        connect(title_, &QLineEdit::textChanged, this, [this] { refresh_ephemeral_save(); });
        connect(body_, &QTextEdit::textChanged, this, [this] { refresh_ephemeral_save(); });
        connect(type_, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [this](int) { refresh_ephemeral_save(); });
        connect(priority_, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [this](int) { refresh_ephemeral_save(); });
        connect(tags_, &QLineEdit::textChanged, this, [this] { refresh_ephemeral_save(); });
        connect(due_enabled_, &QCheckBox::toggled, this, [this](bool) { refresh_ephemeral_save(); });
        connect(due_date_, &QDateTimeEdit::dateTimeChanged, this,
                [this](const QDateTime&) { refresh_ephemeral_save(); });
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
        connect(refresh, &QPushButton::clicked, this, [this] {
            refresh_list();
            status_->setText(QStringLiteral("List refreshed · data remains local"));
        });
        connect(clear_search, &QPushButton::clicked, this, [this] {
            search_->clear();
            refresh_list();
        });
        connect(copy_id, &QPushButton::clicked, this, [this] { copy_selected_id(); });
        connect(copy_record, &QPushButton::clicked, this, [this] { copy_selected_record(); });
        connect(duplicate, &QPushButton::clicked, this, [this] { duplicate_selected(); });
        connect(open_folder, &QPushButton::clicked, this, [this] {
            const QString directory = QFileInfo(path_).absolutePath();
            if (!QDesktopServices::openUrl(QUrl::fromLocalFile(directory))) {
                QMessageBox::warning(this, QStringLiteral("Open store folder"),
                                     QStringLiteral("The system file manager could not be opened."));
            }
        });
        clear_form();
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

        const auto append_record = [this, &filter, &previous](const rift_sticker *record) {
            if (record == nullptr) return;
            const QString title = QString::fromUtf8(record->title);
            const QString body = QString::fromUtf8(record->body);
            const QString tags = sticker_tags(*record);
            if (!filter.isEmpty() &&
                !title.contains(filter, Qt::CaseInsensitive) &&
                !body.contains(filter, Qt::CaseInsensitive) &&
                !tags.contains(filter, Qt::CaseInsensitive)) return;

            auto *item = new QListWidgetItem(
                QStringLiteral("%1 · %2 · P%3\n%4")
                    .arg(type_name(record->type), status_name(record->status))
                    .arg(record->priority).arg(title),
                list_);
            item->setData(Qt::UserRole, QString::fromUtf8(record->id));
            if (QString::fromUtf8(record->id) == previous) list_->setCurrentItem(item);
        };

        if (filter.isEmpty()) {
            rift_attention_projection focus{};
            if (rift_workspace_attention_project(workspace_.get(), 12u, &focus) == RIFT_OK) {
                for (std::size_t i = 0u; i < focus.visible_count; ++i) {
                    append_record(focus.visible[i]);
                }
                for (std::size_t i = 0u; i < count && i < results.size(); ++i) {
                    const rift_sticker *record = results[i];
                    if (record != nullptr &&
                        record->status != static_cast<std::uint8_t>(RIFT_STATUS_ACTIVE)) {
                        append_record(record);
                    }
                }
                if (focus.collapsed_count > 0u) {
                    auto *folded = new QListWidgetItem(
                        QStringLiteral("%1 lower-priority active records folded · search to reveal all")
                            .arg(static_cast<qulonglong>(focus.collapsed_count)), list_);
                    folded->setFlags(Qt::NoItemFlags);
                }
            } else {
                for (std::size_t i = 0u; i < count && i < results.size(); ++i) {
                    append_record(results[i]);
                }
            }
        } else {
            for (std::size_t i = 0u; i < count && i < results.size(); ++i) {
                append_record(results[i]);
            }
        }
    }

    QString capture_editor_state() const
    {
        QStringList fields;
        fields << title_->text()
               << body_->toPlainText()
               << type_->currentData().toString()
               << priority_->currentData().toString()
               << tags_->text()
               << (due_enabled_->isChecked() ? QStringLiteral("1") : QStringLiteral("0"))
               << (due_enabled_->isChecked()
                       ? due_date_->dateTime().toUTC().toString(Qt::ISODateWithMs)
                       : QString());
        return fields.join(QChar(0x1f));
    }

    void refresh_ephemeral_save()
    {
        const bool dirty = capture_editor_state() != editor_baseline_;
        if (dirty && save_button_ == nullptr) {
            save_button_ = new QPushButton(QStringLiteral("Save record"), centralWidget());
            button_layout_->insertWidget(1, save_button_);
            connect(save_button_, &QPushButton::clicked, this, [this] { save_record(); });
        } else if (!dirty && save_button_ != nullptr) {
            button_layout_->removeWidget(save_button_);
            delete save_button_;
            save_button_ = nullptr;
        }
    }

    void mark_editor_clean()
    {
        editor_baseline_ = capture_editor_state();
        if (save_button_ != nullptr) {
            button_layout_->removeWidget(save_button_);
            delete save_button_;
            save_button_ = nullptr;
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
        status_->setText(QStringLiteral("New record · fill the fields to create a save action"));
        mark_editor_clean();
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
        mark_editor_clean();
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

    void copy_selected_id()
    {
        if (selected_id_.isEmpty()) {
            QMessageBox::information(this, QStringLiteral("Select a record"),
                                     QStringLiteral("Select a record before copying its ID."));
            return;
        }
        QApplication::clipboard()->setText(selected_id_);
        status_->setText(QStringLiteral("Record ID copied to clipboard"));
    }

    void copy_selected_record()
    {
        if (selected_id_.isEmpty()) {
            QMessageBox::information(this, QStringLiteral("Select a record"),
                                     QStringLiteral("Select a record before copying it."));
            return;
        }
        const QByteArray id = selected_id_.toUtf8();
        const rift_sticker *record = rift_workspace_find(workspace_.get(), id.constData());
        if (record == nullptr) {
            QMessageBox::warning(this, QStringLiteral("Record missing"),
                                 QStringLiteral("The selected record no longer exists."));
            return;
        }
        const QString payload = QStringLiteral(
            "Title: %1\nType: %2\nStatus: %3\nPriority: %4\nTags: %5\nDue: %6\n\n%7")
            .arg(QString::fromUtf8(record->title),
                 type_name(record->type),
                 status_name(record->status))
            .arg(record->priority)
            .arg(sticker_tags(*record),
                 record->due_epoch_ms == 0u
                     ? QStringLiteral("not set")
                     : QDateTime::fromMSecsSinceEpoch(
                           static_cast<qint64>(record->due_epoch_ms)).toLocalTime().toString(Qt::ISODate),
                 QString::fromUtf8(record->body));
        QApplication::clipboard()->setText(payload);
        status_->setText(QStringLiteral("Record copied to clipboard"));
    }

    void duplicate_selected()
    {
        if (selected_id_.isEmpty()) {
            QMessageBox::information(this, QStringLiteral("Select a record"),
                                     QStringLiteral("Select a record before duplicating it."));
            return;
        }
        const QByteArray source_id = selected_id_.toUtf8();
        const rift_sticker *source = rift_workspace_find(workspace_.get(), source_id.constData());
        if (source == nullptr) {
            QMessageBox::warning(this, QStringLiteral("Record missing"),
                                 QStringLiteral("The selected record no longer exists."));
            return;
        }

        rift_sticker copy = *source;
        const QByteArray new_id = QUuid::createUuid().toString(QUuid::WithoutBraces).toUtf8();
        QString error;
        if (!copy_text(copy.id, sizeof(copy.id), QString::fromUtf8(new_id),
                       QStringLiteral("ID"), &error) ||
            !copy_text(copy.title, sizeof(copy.title),
                       QString::fromUtf8(source->title) + QStringLiteral(" (copy)"),
                       QStringLiteral("Title"), &error)) {
            QMessageBox::warning(this, QStringLiteral("Cannot duplicate record"), error);
            return;
        }
        copy.status = static_cast<std::uint8_t>(RIFT_STATUS_ACTIVE);
        copy.created_ms = now_ms();
        copy.updated_ms = copy.created_ms;
        const rift_result result = rift_workspace_add(workspace_.get(), &copy);
        if (result != RIFT_OK) {
            QMessageBox::warning(this, QStringLiteral("Duplicate rejected"),
                                 QString::fromLatin1(rift_result_name(result)));
            return;
        }
        selected_id_ = QString::fromUtf8(copy.id);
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
    QString editor_baseline_;
    QHBoxLayout *button_layout_{nullptr};
    QPushButton *save_button_{nullptr};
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

} // namespace

int main(int argc, char **argv)
{
    QApplication application(argc, argv);
    application.setStyleSheet(QStringLiteral(
        "QMainWindow, QWidget { background:#050505; color:#FFFFFF; }"
        "QMenuBar, QMenu, QStatusBar { background:#141414; color:#F5EED6; border-color:#4A4A4A; }"
        "QGroupBox, QListWidget, QTextEdit, QLineEdit, QDateTimeEdit, QComboBox {"
        " background:#141414; color:#FFFFFF; border:1px solid #4A4A4A; border-radius:6px; padding:6px; }"
        "QPushButton { background:#1F1F1F; color:#FFFFFF; border:1px solid #4A4A4A; border-radius:6px; padding:8px 12px; }"
        "QPushButton:hover { border-color:#FFE600; color:#FFE600; }"
        "QPushButton:pressed { background:#2E2E2E; }"
        "QLineEdit:focus, QTextEdit:focus, QDateTimeEdit:focus, QComboBox:focus { border:2px solid #F7FF00; }"
        "QListWidget::item:selected { background:#2E2E2E; color:#FFE600; }"
        "QScrollBar:vertical { background:#141414; width:11px; margin:2px; }"
        "QScrollBar::handle:vertical { background:#4A4A4A; min-height:24px; border-radius:5px; }"
    ));
    QCoreApplication::setOrganizationName(QStringLiteral("Ivan-VHS"));
    QCoreApplication::setApplicationName(QStringLiteral("MEMENTO"));
    if (application.arguments().contains(QStringLiteral("--self-test"))) {
        return self_test();
    }
    MainWindow window;
    window.show();
    return application.exec();
}
