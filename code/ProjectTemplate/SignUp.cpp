#include "SignUp.h"

bool SignUp::signupRegister(const std::string& username, const std::string& password, const std::string& role) {
    if (username.empty() || password.empty() || role.empty()) return false;
    if (users_.count(username)) return false;
    users_[username] = {password, role};
    return true;
}
