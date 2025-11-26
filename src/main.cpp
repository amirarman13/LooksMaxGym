
// Example usage
#include "utils/MySQLConnection.h"
#include "models/admin.h"
#include "models/category.h"
#include "models/member.h"
#include "models/subscription.h"
#include "migration.h"

int main() {
    try {
        // Use your actual DB name here
        MySQLConnection conn("127.0.0.1", 33060, "root", "root", "looksmax");

        if (conn.connect()) {
            // Run migrations on startup
            runMigrations(*conn.getSession());

            mysqlx::Session& session = *conn.getSession();

            // Seeder logic using models
            // Seed admin
            if (!Admin::exists(session, "admin")) {
                Admin::create(session, "admin", "admin123");
                std::cout << "Admin user seeded.\n";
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
                    std::cout << "Category '" << cat.name << "' seeded.\n";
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
                std::cout << "Member 'member1' seeded.\n";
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
                std::cout << "Subscription for 'member1' seeded.\n";
            }

            std::cout << "Migrations and sample data inserted.\n";
            std::cin.get();
        }
    } catch (const mysqlx::Error& err) {
        std::cerr << "MySQL Error: " << err.what() << std::endl;
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Standard exception: " << ex.what() << std::endl;
        return 1;
    }
    return 0;
}