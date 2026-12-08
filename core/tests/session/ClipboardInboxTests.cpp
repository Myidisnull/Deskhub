#include "Tests.h"
#include "support/TestSupport.h"

#include "deskhub/session/ClipboardInbox.h"

#include <cstdio>
#include <string>

using namespace deskhub;

namespace {

void TestAnytimeWritesAtOnce() {
    std::printf("[clipinbox] a desktop that allows background writes takes text at once...\n");
    ClipboardInbox inbox(ClipboardAccess::Anytime);
    inbox.Receive("from host");
    const auto text = inbox.TakeWritable(false);
    Check(text.value_or("") == "from host", "an unfocused window may still write");
    Check(!inbox.TakeWritable(true).has_value(), "the text is handed out only once");
    Check(inbox.CanReadLocal(false), "and the local clipboard may be read in the background");
}

void TestWhileFocusedWaitsForFocus() {
    std::printf("[clipinbox] a focus-gated desktop keeps text until the window is focused...\n");
    ClipboardInbox inbox(ClipboardAccess::WhileFocused);
    inbox.Receive("copied on host");
    Check(!inbox.TakeWritable(false).has_value(), "nothing is written while unfocused");
    Check(!inbox.TakeWritable(false).has_value(), "and the text is still held, not dropped");
    Check(inbox.TakeWritable(true).value_or("") == "copied on host",
        "focus brings the held text out");
    Check(!inbox.TakeWritable(true).has_value(), "exactly once");
}

void TestNewestTextWins() {
    std::printf("[clipinbox] only the newest remote copy is kept...\n");
    ClipboardInbox inbox(ClipboardAccess::WhileFocused);
    inbox.Receive("first");
    inbox.Receive("second");
    Check(inbox.TakeWritable(true).value_or("") == "second", "the later copy replaces the earlier");
}

void TestEmptyTextIsIgnored() {
    std::printf("[clipinbox] empty text never clears what is held...\n");
    ClipboardInbox inbox(ClipboardAccess::WhileFocused);
    inbox.Receive("kept");
    inbox.Receive("");
    Check(inbox.TakeWritable(true).value_or("") == "kept", "an empty copy is dropped");
    inbox.Receive("");
    Check(!inbox.TakeWritable(true).has_value(), "and alone it yields nothing");
}

void TestLocalReadsWaitBehindPendingText() {
    std::printf("[clipinbox] the local clipboard is not read over unwritten remote text...\n");
    ClipboardInbox inbox(ClipboardAccess::WhileFocused);
    Check(!inbox.CanReadLocal(false), "an unfocused window cannot read");
    Check(inbox.CanReadLocal(true), "a focused one can");
    inbox.Receive("pending");
    Check(!inbox.CanReadLocal(true), "held remote text must land before the local copy is read");
    inbox.TakeWritable(true);
    Check(inbox.CanReadLocal(true), "once written, reading resumes");
}

}

void RunClipboardInboxTests() {
    TestAnytimeWritesAtOnce();
    TestWhileFocusedWaitsForFocus();
    TestNewestTextWins();
    TestEmptyTextIsIgnored();
    TestLocalReadsWaitBehindPendingText();
}
