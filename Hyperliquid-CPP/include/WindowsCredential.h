
#ifndef WINDOWS_CREDENTIAL_H
#define WINDOWS_CREDENTIAL_H

#ifdef _WIN32

#include <windows.h>
#include <wincred.h>

#include <array>
#include <cstdint>
#include <cstddef>
#include <stdexcept>

#pragma comment(lib, "Advapi32.lib")

class SecureKey {
private:
    std::array<uint8_t, 32> data_{};
    bool locked_ = false;

public:
    SecureKey() {
        locked_ = VirtualLock(
            data_.data(),
            data_.size()
        ) != 0;

        if (!locked_) {
            throw std::runtime_error(
                "Failed to lock private key memory."
            );
        }
    }

    // Prevent copying and moving
    SecureKey(const SecureKey&) = delete;
    SecureKey& operator=(const SecureKey&) = delete;

    SecureKey(SecureKey&&) = delete;
    SecureKey& operator=(SecureKey&&) = delete;

    void clear() noexcept {
        SecureZeroMemory(
            data_.data(),
            data_.size()
        );
    }

    ~SecureKey() {
        clear();

        if (locked_) {
            VirtualUnlock(
                data_.data(),
                data_.size()
            );
        }
    }

    uint8_t* data() noexcept {
        return data_.data();
    }

    const uint8_t* data() const noexcept {
        return data_.data();
    }

    size_t size() const noexcept {
        return data_.size();
    }
};


class WindowsCredential {
private:
    static constexpr wchar_t TARGET[] =
        L"HyperliquidCPP";

    static int hexValue(char c) noexcept {
        if (c >= '0' && c <= '9')
            return c - '0';

        if (c >= 'a' && c <= 'f')
            return c - 'a' + 10;

        if (c >= 'A' && c <= 'F')
            return c - 'A' + 10;

        return -1;
    }

public:
    static void loadPrivateKey(SecureKey& key) {

        key.clear();

        PCREDENTIALW rawCredential = nullptr;

        if (!CredReadW(
            TARGET,
            CRED_TYPE_GENERIC,
            0,
            &rawCredential
        )) {
            throw std::runtime_error(
                "Could not retrieve Hyperliquid credential."
            );
        }

        struct CredentialGuard {
            PCREDENTIALW credential;

            ~CredentialGuard() {
                if (credential) {
                    if (credential->CredentialBlob &&
                        credential->CredentialBlobSize > 0) {

                        SecureZeroMemory(
                            credential->CredentialBlob,
                            credential->CredentialBlobSize
                        );
                    }

                    CredFree(credential);
                }
            }
        } guard{ rawCredential };

        if (!rawCredential->CredentialBlob) {
            throw std::runtime_error(
                "Credential blob is empty."
            );
        }

        const auto* blob =
            reinterpret_cast<const char*>(
                rawCredential->CredentialBlob
                );

        const size_t length =
            rawCredential->CredentialBlobSize;

        size_t offset = 0;

        if (length == 66 &&
            blob[0] == '0' &&
            (blob[1] == 'x' || blob[1] == 'X')) {

            offset = 2;
        }
        else if (length != 64) {
            throw std::runtime_error(
                "Invalid private key length."
            );
        }

        for (size_t i = 0; i < 32; ++i) {

            const int high =
                hexValue(blob[offset + i * 2]);

            const int low =
                hexValue(blob[offset + i * 2 + 1]);

            if (high < 0 || low < 0) {
                key.clear();

                throw std::runtime_error(
                    "Invalid hexadecimal private key."
                );
            }

            key.data()[i] =
                static_cast<uint8_t>(
                    (high << 4) | low
                    );
        }
    }
};

#endif
#endif
