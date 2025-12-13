#pragma once
#include "../models/admin.h"
#include <string>
#include <memory>

class SessionManager {
private:
    static SessionManager* instance;
    Admin* currentUser;
    bool loggedIn;

    SessionManager() : currentUser(nullptr), loggedIn(false) {}

public:
    // Get singleton instance
    static SessionManager& getInstance() {
        if (!instance) {
            instance = new SessionManager();
        }
        return *instance;
    }

    // Login user
    void login(const Admin& user) {
        if (currentUser) {
            delete currentUser;
        }
        currentUser = new Admin(user);
        loggedIn = true;
    }

    // Logout user
    void logout() {
        if (currentUser) {
            delete currentUser;
            currentUser = nullptr;
        }
        loggedIn = false;
    }

    // Check if user is logged in
    bool isLoggedIn() const {
        return loggedIn;
    }

    // Get current user
    const Admin* getCurrentUser() const {
        return currentUser;
    }

    // Get current user ID
    int getCurrentUserID() const {
        return currentUser ? currentUser->admin_ID : -1;
    }

    // Get current username
    std::string getCurrentUsername() const {
        return currentUser ? currentUser->username : "";
    }

    // Destructor
    ~SessionManager() {
        if (currentUser) {
            delete currentUser;
        }
    }
};

// Initialize static member
SessionManager* SessionManager::instance = nullptr;
