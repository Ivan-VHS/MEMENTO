import RepoBridgeC

/// Checks the bounded RIFT sticker envelope; Reaper remains the canonical domain validator.
public enum MementoRiftBridge {
    public static func isValidStickerEnvelope(id: String, title: String, body: String, type: UInt8, priority: UInt8, status: UInt8) -> Bool {
        id.withCString { idPointer in
            title.withCString { titlePointer in
                body.withCString { bodyPointer in
                    memento_sticker_envelope_valid(idPointer, id.utf8.count + 1, titlePointer, title.utf8.count + 1, bodyPointer, body.utf8.count + 1, type, priority, status) != 0
                }
            }
        }
    }
}
