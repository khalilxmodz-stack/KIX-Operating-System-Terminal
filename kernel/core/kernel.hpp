#pragma once

class Kernel {
public:
    [[noreturn]] void Start();

private:
    void PrintBanner();
    void InitializeCore();
    void RunSelfTests();
    [[noreturn]] void WaitForInterrupts();
};
