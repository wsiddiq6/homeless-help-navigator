#ifndef SIGNUP_H
#define SIGNUP_H

#include <string>
#include <unordered_map>

class SignUp {
private:
    std::unordered_map<std::string, std::pair<std::string,std::string>> users_; // user -> (pass, role)

public:
    bool signupRegister(const std::string& username, const std::string& password, const std::string& role);
    bool authenticate(const std::string& username, const std::string& password, std::string& role) const;
    const std::unordered_map<std::string, std::pair<std::string, std::string>>& getUsers() const { return users_; }
    void setUsername(std::string) {} // placeholders for later UI wiring
    void setPassword(std::string) {}
};

#endif // SIGNUP_H
