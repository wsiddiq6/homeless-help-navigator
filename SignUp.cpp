#include "SignUp.h"

bool SignUp::signupRegister(const std::string& username, const std::string& password, const std::string& role) {
    if (username.empty() || password.empty() || role.empty()) return false;
    if (users_.count(username)) return false;
    users_[username] = {password, role};
    return true;
}

bool SignUp::authenticate(const std::string& username, const std::string& password, std::string& role) const {
    auto it = users_.find(username);
    if (it == users_.end()) return false;
    if (it->second.first != password) return false;
    role = it->second.second;
    return true;
}
