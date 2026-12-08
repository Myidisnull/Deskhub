#pragma once
#include <optional>
#include <string>

namespace deskhub {

enum class ClipboardAccess { Anytime,
    WhileFocused };

class ClipboardInbox {
public:
    explicit ClipboardInbox(ClipboardAccess access) : access_(access) {}

    void Receive(std::string text);
    std::optional<std::string> TakeWritable(bool focused);
    bool CanReadLocal(bool focused) const;

private:
    bool Reachable(bool focused) const;

    ClipboardAccess access_;
    std::optional<std::string> pending_{};
};

}
