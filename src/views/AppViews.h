#pragma once
#include "utils/MySQLConnection.h"
#include "utils/UIHelper.h"
#include "utils/SessionManager.h"
#include "models/admin.h"
#include <iostream>
#include <string>

class AppViews {
private:
    mysqlx::Session& session;
    SessionManager& sessionManager;

public:
    AppViews(mysqlx::Session& sess) 
        : session(sess), sessionManager(SessionManager::getInstance()) {}

    // Welcome screen
    int showWelcome() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("LOOKSMAX GYM MANAGEMENT SYSTEM");
        
        std::cout << "Welcome to the Gym Management System!\n\n";
        
        std::vector<std::string> options = {
            "Login",
            "Register",
            "Exit"
        };
        
        UIHelper::displayMenuOptions(options);
        
        return UIHelper::getMenuChoice(3);
    }

    // Login view
    bool showLogin() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("LOGIN");
        
        std::string username = UIHelper::getInput("Username: ");
        std::string password = UIHelper::getPassword("Password: ");
        
        try {
            // Check if admin exists
            if (!Admin::exists(session, username)) {
                UIHelper::displayError("Username not found!");
                return false;
            }
            
            // Get admin and verify password
            Admin admin = Admin::getByUsername(session, username);
            
            if (admin.password != password) {
                UIHelper::displayError("Invalid password!");
                return false;
            }
            
            // Login successful
            sessionManager.login(admin);
            UIHelper::displaySuccess("Login successful! Welcome, " + admin.username + "!");
            return true;
            
        } catch (const std::exception& ex) {
            UIHelper::displayError(std::string("Login failed: ") + ex.what());
            return false;
        }
    }

    // Register view
    bool showRegister() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("REGISTER");
        
        std::string username = UIHelper::getInput("Choose a username: ");
        
        // Validate username
        if (username.empty()) {
            UIHelper::displayError("Username cannot be empty!");
            return false;
        }
        
        try {
            // Check if username already exists
            if (Admin::exists(session, username)) {
                UIHelper::displayError("Username already exists! Please choose another.");
                return false;
            }
            
            std::string password = UIHelper::getPassword("Choose a password: ");
            std::string confirmPassword = UIHelper::getPassword("Confirm password: ");
            
            // Validate password
            if (password.empty()) {
                UIHelper::displayError("Password cannot be empty!");
                return false;
            }
            
            if (password != confirmPassword) {
                UIHelper::displayError("Passwords do not match!");
                return false;
            }
            
            // Create admin
            Admin::create(session, username, password);
            
            UIHelper::displaySuccess("Registration successful! You can now login.");
            return true;
            
        } catch (const std::exception& ex) {
            UIHelper::displayError(std::string("Registration failed: ") + ex.what());
            return false;
        }
    }

    // Main menu after login
    int showMainMenu() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("MAIN MENU");
        
        std::cout << "Logged in as: " << sessionManager.getCurrentUsername() << "\n\n";
        
        std::vector<std::string> options = {
            "Manage Members",
            "Manage Categories",
            "Manage Subscriptions",
            "View Reports",
            "Account Settings",
            "Logout"
        };
        
        UIHelper::displayMenuOptions(options);
        
        return UIHelper::getMenuChoice(6);
    }

    // Placeholder for Members Management
    void showMembersManagement() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("MEMBERS MANAGEMENT");
        UIHelper::displayInfo("Members management feature coming soon...");
    }

    // Placeholder for Categories Management
    void showCategoriesManagement() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("CATEGORIES MANAGEMENT");
        UIHelper::displayInfo("Categories management feature coming soon...");
    }

    // Placeholder for Subscriptions Management
    void showSubscriptionsManagement() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("SUBSCRIPTIONS MANAGEMENT");
        UIHelper::displayInfo("Subscriptions management feature coming soon...");
    }

    // Placeholder for Reports
    void showReports() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("REPORTS");
        UIHelper::displayInfo("Reports feature coming soon...");
    }

    // Account Settings
    void showAccountSettings() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("ACCOUNT SETTINGS");
        
        std::cout << "Username: " << sessionManager.getCurrentUsername() << "\n";
        std::cout << "User ID: " << sessionManager.getCurrentUserID() << "\n\n";
        
        std::vector<std::string> options = {
            "Change Password",
            "Back to Main Menu"
        };
        
        UIHelper::displayMenuOptions(options);
        int choice = UIHelper::getMenuChoice(2);
        
        if (choice == 1) {
            changePassword();
        }
    }

private:
    void changePassword() {
        UIHelper::clearScreen();
        UIHelper::displayHeader("CHANGE PASSWORD");
        
        std::string currentPassword = UIHelper::getPassword("Current password: ");
        
        // Verify current password
        const Admin* currentUser = sessionManager.getCurrentUser();
        if (!currentUser || currentUser->password != currentPassword) {
            UIHelper::displayError("Current password is incorrect!");
            return;
        }
        
        std::string newPassword = UIHelper::getPassword("New password: ");
        std::string confirmPassword = UIHelper::getPassword("Confirm new password: ");
        
        if (newPassword.empty()) {
            UIHelper::displayError("Password cannot be empty!");
            return;
        }
        
        if (newPassword != confirmPassword) {
            UIHelper::displayError("Passwords do not match!");
            return;
        }
        
        try {
            Admin::updatePassword(session, currentUser->admin_ID, newPassword);
            
            // Update session with new password
            Admin updatedUser = Admin::getByUsername(session, currentUser->username);
            sessionManager.login(updatedUser);
            
            UIHelper::displaySuccess("Password changed successfully!");
        } catch (const std::exception& ex) {
            UIHelper::displayError(std::string("Failed to change password: ") + ex.what());
        }
    }
};
