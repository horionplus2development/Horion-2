#pragma once

#include <Misc/DeviceIdSpoofer.h>
#include <Misc/EditionFaker.h>
#include <Misc/Offlog.h>
#include <cstdint>
#include <utility>

class LoginHooks {
public:
    static bool install();

private:
    static constexpr size_t ArgumentCount = 26;
    static constexpr size_t LoginKeysArgument = 1;
    static constexpr size_t CertificateArgument = 2;
    static constexpr size_t DeviceIdArgument = 10;
    static constexpr size_t LatestDeviceIdArgument = 7;
    static constexpr size_t LatestPlatformArgument = 1;
    static constexpr size_t InlineTextCapacity = 16;

    struct DeviceIdText {
        union {
            char inlineText[InlineTextCapacity];
            char* heapText;
        };
        size_t length;
        size_t capacity;
    };

    template <size_t> struct Argument {
        using Type = uint64_t;
    };

    template <typename Indices> struct LoginRequest;

    template <size_t... Index> struct LoginRequest<std::index_sequence<Index...>> {
        static inline void* (*original)(typename Argument<Index>::Type...) = nullptr;

        static void* detour(typename Argument<Index>::Type... arguments) {
            uint64_t values[] = { arguments... };
            if (!GameVersion::isLatest()) values[CertificateArgument] = chooseCertificate(values[CertificateArgument], values[LoginKeysArgument]);
            replaceDeviceId(values[GameVersion::isLatest() ? LatestDeviceIdArgument : DeviceIdArgument]);
            if (editionFaker->isEnabled()) hookDeviceOs(GameVersion::isLatest() ? latestPlatform(values[LatestPlatformArgument]) : findPlatform());
            isLoggingIn = true;
            void* result = original(values[Index]...);
            isLoggingIn = false;
            return result;
        }
    };

    using LoginRequestHook = LoginRequest<std::make_index_sequence<ArgumentCount>>;

    static int deviceOsDetour(void* platform);
    static void* findPlatform();
    static void* latestPlatform(uint64_t reference);
    static void hookDeviceOs(void* platform);
    static void replaceDeviceId(uint64_t argument);
    static uint64_t chooseCertificate(uint64_t certificate, uint64_t loginKeys);

    static inline int (*originalDeviceOs)(void*) = nullptr;
    static inline const DeviceIdSpoofer* deviceIdSpoofer = nullptr;
    static inline const EditionFaker* editionFaker = nullptr;
    static inline const Offlog* offlog = nullptr;
    static inline bool deviceOsHookAttempted = false;
    static inline thread_local bool isLoggingIn = false;
};
