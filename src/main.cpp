
#include "utils/MySQLConnection.h"
#include "models/admin.h"
#include "models/category.h"
#include "models/member.h"
#include "models/subscription.h"
#include "migration.h"
#include "views/AppViews.h"
#include "utils/SessionManager.h"
#include <iostream>

// Function to seed initial data
void seedDatabase(mysqlx::Session& session) {
    // Seed admin
    if (!Admin::exists(session, "admin")) {
        Admin::create(session, "admin", "admin123");
        std::cout << "[SEED] Admin user created (username: admin, password: admin123)\n";
    }

    // Seed categories
    struct CategorySeed { std::string name; double fee; };
    std::vector<CategorySeed> categories = {
        {"Standard", 50.0},
        {"Premium", 100.0}
    };
    for (const auto& cat : categories) {
        if (!Category::exists(session, cat.name)) {
            Category::create(session, cat.name, cat.fee);
            std::cout << "[SEED] Category '" << cat.name << "' created\n";
        }
    }

    // Get category_ID for Standard
    int standardCatID = 1;
    try {
        auto catObj = Category::getByName(session, "Standard");
        standardCatID = catObj.category_ID;
    } catch (...) {}

    // Seed member
    if (!Member::exists(session, "member1")) {
        Member::create(session, standardCatID, "member1", "Male", "0123456789", "123 Main St", "2025-11-22");
        std::cout << "[SEED] Member 'member1' created\n";
    }

    // Get member_ID for member1
    int member1ID = 1;
    try {
        auto memObj = Member::getByName(session, "member1");
        member1ID = memObj.member_ID;
    } catch (...) {}

    // Seed subscription
    if (!Subscription::exists(session, member1ID, "2025-11-22")) {
        Subscription::create(session, "2025-11-22", "2026-11-22", "Paid", 50.0, member1ID);
        std::cout << "[SEED] Subscription for 'member1' created\n";
    }
}

int main() {
    // Enable UTF-8 support for Unicode characters on Windows
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    try {
        // Connect to database
        MySQLConnection conn("127.0.0.1", 33060, "root", "root", "looksmax");

        if (!conn.connect()) {
            std::cerr << "Failed to connect to database!\n";
            return 1;
        }

        mysqlx::Session& session = *conn.getSession();

        // Run migrations on startup
        std::cout << "Running migrations...\n";
        runMigrations(session);
        std::cout << "Migrations completed.\n\n";

        // Seed initial data
        std::cout << "Seeding initial data...\n";
        seedDatabase(session);
        std::cout << "Database ready!\n\n";
        
        std::cout << "Press ENTER to start the application...";
        std::cin.get();

        // Initialize views
        AppViews views(session);
        SessionManager& sessionManager = SessionManager::getInstance();

        bool running = true;

        while (running) {
            if (!sessionManager.isLoggedIn()) {
                // Show welcome screen
                int choice = views.showWelcome();

                switch (choice) {
                    case 1: // Login
                        views.showLogin();
                        break;
                    case 2: // Register
                        views.showRegister();
                        break;
                    case 3: // Exit
                        running = false;
                        break;
                    default:
                        UIHelper::displayError("Invalid choice! Please try again.");
                        break;
                }
            } else {
                // Show main menu (user is logged in)
                int choice = views.showMainMenu();

                switch (choice) {
                    case 1: // Manage Members
                        views.showMembersManagement();
                        break;
                    case 2: // Manage Categories
                        views.showCategoriesManagement();
                        break;
                    case 3: // Manage Subscriptions
                        views.showSubscriptionsManagement();
                        break;
                    case 4: // View Reports
                        views.showReports();
                        break;
                    case 5: // Account Settings
                        views.showAccountSettings();
                        break;
                    case 6: // Logout
                        sessionManager.logout();
                        UIHelper::displaySuccess("Logged out successfully!");
                        break;
                    default:
                        UIHelper::displayError("Invalid choice! Please try again.");
                        break;
                }
            }
        }

        UIHelper::clearScreen();
        std::cout << "\nThank you for using LooksMax Gym Management System!\n";
        std::cout << "Goodbye!\n\n";

    } catch (const mysqlx::Error& err) {
        std::cerr << "\n[MySQL Error] " << err.what() << std::endl;
        std::cout << "\nPress ENTER to exit...";
        std::cin.get();
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "\n[Error] " << ex.what() << std::endl;
        std::cout << "\nPress ENTER to exit...";
        std::cin.get();
        return 1;
    }
    
    return 0;
}