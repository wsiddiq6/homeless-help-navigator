#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include <string>

/**
 * Singleton class to manage the current user session.
 * Tracks logged-in user, role, and provides session state.
 */
class SessionManager {
public:
    enum class UserRole {
        None,
        Donor,
        Volunteer,
        Admin
    };

    // Singleton access
    static SessionManager& instance();

    // Session management
    void login(const std::string& username, UserRole role);
    void logout();
    bool isLoggedIn() const;

    // Getters
    std::string getUsername() const;
    UserRole getRole() const;
    bool isAdmin() const;
    bool isDonor() const;
    bool isVolunteer() const;

private:
    SessionManager() = default;
    ~SessionManager() = default;
    SessionManager(const SessionManager&) = delete;
    SessionManager& operator=(const SessionManager&) = delete;

    std::string username_;
    UserRole role_{UserRole::None};
    bool loggedIn_{false};
};

#endif // SESSIONMANAGER_H
