#pragma once

class SignalHandler {
public:
    static void install();
    static bool stop_requested();
};
