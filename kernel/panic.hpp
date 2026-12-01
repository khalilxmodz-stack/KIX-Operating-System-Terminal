#pragma once

class Panic {
public:
    [[noreturn]] static void Halt(const char* reason);
};
