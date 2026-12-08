#include "deskhub/session/ClipboardInbox.h"

#include <utility>

namespace deskhub {

void ClipboardInbox::Receive(std::string text) {
    if (text.empty()) return;
    pending_ = std::move(text);
}

std::optional<std::string> ClipboardInbox::TakeWritable(bool focused) {
    if (!pending_ || !Reachable(focused)) return std::nullopt;
    return std::exchange(pending_, std::nullopt);
}

bool ClipboardInbox::CanReadLocal(bool focused) const {
    return !pending_ && Reachable(focused);
}

bool ClipboardInbox::Reachable(bool focused) const {
    return access_ == ClipboardAccess::Anytime || focused;
}

}
