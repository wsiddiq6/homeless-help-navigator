#include "sessionmanager.h"

SessionManager& SessionManager::instance() {
    static SessionManager instance;
    return instance;
}

void SessionManager::login(const std::string& username, UserRole role) {
    username_ = username;
    role_ = role;
    loggedIn_ = true;
}

void SessionManager::logout() {
    username_.clear();
    role_ = UserRole::None;
    loggedIn_ = false;
}

bool SessionManager::isLoggedIn() const {
    return loggedIn_;
}

std::string SessionManager::getUsername() const {
    return username_;
}

SessionManager::UserRole SessionManager::getRole() const {
    return role_;
}

bool SessionManager::isAdmin() const {
    return loggedIn_ && role_ == UserRole::Admin;
}

bool SessionManager::isDonor() const {
    return loggedIn_ && role_ == UserRole::Donor;
}

bool SessionManager::isVolunteer() const {
    return loggedIn_ && role_ == UserRole::Volunteer;
}
