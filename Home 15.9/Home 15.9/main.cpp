#include "chat.h"
#include <iostream>

int main() {
    Chat c;
    char login1[LOGINLENGTH] = "user1";
    char pass1[] = "mypassword";

    c.reg(login1, pass1, strlen(pass1));

    if (c.login(login1, pass1, strlen(pass1)))
        std::cout << "Login success!\n";
    else
        std::cout << "Login failed!\n";

    return 0;
}
