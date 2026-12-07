#include "../IOSWorldPreamble.h"
#include <atomic>
#include <cstdint>
#include <thread>

int main() {
    const DWORD firstTls = TlsAlloc();
    const DWORD secondTls = TlsAlloc();
    if (firstTls == secondTls) return 1;

    int mainThreadValue = 41;
    if (!TlsSetValue(firstTls, &mainThreadValue)) return 2;
    if (TlsGetValue(firstTls) != &mainThreadValue) return 3;
    if (TlsGetValue(secondTls) != nullptr) return 4;

    std::atomic<bool> workerPassed{false};
    int workerValue = 73;
    std::thread worker([&]() {
        if (TlsGetValue(firstTls) != nullptr) return;
        if (!TlsSetValue(firstTls, &workerValue)) return;
        if (TlsGetValue(firstTls) != &workerValue) return;
        workerPassed.store(true, std::memory_order_release);
    });
    worker.join();
    if (!workerPassed.load(std::memory_order_acquire)) return 5;
    if (TlsGetValue(firstTls) != &mainThreadValue) return 6;

    CRITICAL_SECTION section;
    InitializeCriticalSection(&section);
    EnterCriticalSection(&section);
    EnterCriticalSection(&section);
    LeaveCriticalSection(&section);
    LeaveCriticalSection(&section);

    int protectedValue = 0;
    std::thread first([&]() {
        for (int i = 0; i < 2000; ++i) {
            EnterCriticalSection(&section);
            ++protectedValue;
            LeaveCriticalSection(&section);
        }
    });
    std::thread second([&]() {
        for (int i = 0; i < 2000; ++i) {
            EnterCriticalSection(&section);
            ++protectedValue;
            LeaveCriticalSection(&section);
        }
    });
    first.join();
    second.join();
    DeleteCriticalSection(&section);
    if (protectedValue != 4000) return 7;

    volatile __int64 atomicValue = 10;
    if (InterlockedLoadAcquire64(&atomicValue) != 10) return 8;
    if (InterlockedCompareExchangeRelease64(&atomicValue, 20, 10) != 10) return 9;
    if (InterlockedLoadAcquire64(&atomicValue) != 20) return 10;
    if (InterlockedCompareExchangeRelease64(&atomicValue, 30, 10) != 20) return 11;
    if (InterlockedLoadAcquire64(&atomicValue) != 20) return 12;

    void* memory = XPhysicalAlloc(256, 0, 64, PAGE_READWRITE);
    if (memory == nullptr) return 13;
    if (reinterpret_cast<std::uintptr_t>(memory) % 64 != 0) return 14;
    XMemSet(memory, 0x5a, 256);
    unsigned char copied[256] = {};
    XMemCpy(copied, memory, sizeof(copied));
    for (unsigned char value : copied) {
        if (value != 0x5a) {
            XPhysicalFree(memory);
            return 15;
        }
    }
    XPhysicalFree(memory);

    return 0;
}
