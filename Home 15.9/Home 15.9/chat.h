#pragma once
#include "sha1.h"
#include <string.h>

#define SIZE 10
#define LOGINLENGTH 10

class Chat {
public:
    Chat();
    void reg(char _login[LOGINLENGTH], char _pass[], int pass_length);
    bool login(char _login[LOGINLENGTH], char _pass[], int pass_length);

private:
    enum enPairStatus { free, engaged, deleted };

    struct AuthData {
        AuthData() : login(""), pass_sha1_hash(0), status(free) {}
        ~AuthData() { if (pass_sha1_hash) delete[] pass_sha1_hash; }
        AuthData(char _login[LOGINLENGTH], uint* sh1) {
            strcpy_s(login, _login);
            pass_sha1_hash = sh1;
            status = engaged;
        }
        char login[LOGINLENGTH];
        uint* pass_sha1_hash;
        enPairStatus status;
    };

    AuthData data[SIZE];
    int data_count;

    int hash_func(char login[LOGINLENGTH], int i);
};
