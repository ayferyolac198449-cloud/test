#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <random>
#include <algorithm>
#include <ctime>
#include <iomanip>

using namespace std;

// Генератор случайных чисел
class RandomGenerator {
private:
    mt19937 gen;

public:
    RandomGenerator() : gen(static_cast<unsigned int>(time(nullptr))) {}

    int getInt(int min, int max) {
        uniform_int_distribution<> dis(min, max);
        return dis(gen);
    }

    double getDouble(double min, double max) {
        uniform_real_distribution<> dis(min, max);
        return dis(gen);
    }
};

// Класс предмета
class Item {
protected:
    string name;
    int price;

public:
    Item(const string& n, int p) : name(n), price(p) {}
    virtual ~Item() = default;

    string getName() const { return name; }
    int getPrice() const { return price; }

    virtual void use() = 0;
    virtual string getDescription() const = 0;
};

// Зелье здоровья
class HealthPotion : public Item {
private:
    int healAmount;

public:
    HealthPotion(int heal = 50)
        : Item("Зелье здоровья", 25), healAmount(heal) {}

    void use() override {
        cout << "Вы использовали зелье здоровья и восстановили "
             << healAmount << " HP!\n";
    }

    int getHealAmount() const { return healAmount; }

    string getDescription() const override {
        return "Восстанавливает " + to_string(healAmount) + " HP";
    }
};

// Зелье маны
class ManaPotion : public Item {
private:
    int manaAmount;

public:
    ManaPotion(int mana = 30)
        : Item("Зелье маны", 20), manaAmount(mana) {}

    void use() override {
        cout << "Вы использовали зелье маны и восстановили "
             << manaAmount << " MP!\n";
    }

    int getManaAmount() const { return manaAmount; }

    string getDescription() const override {
        return "Восстанавливает " + to_string(manaAmount) + " MP";
    }
};

// Класс сущности (базовый для игрока и врагов)
class Entity {
protected:
    string name;
    int maxHp;
    int currentHp;
    int maxMp;
    int currentMp;
    int attack;
    int defense;
    int level;

public:
    Entity(const string& n, int hp, int mp, int atk, int def, int lvl)
        : name(n), maxHp(hp), currentHp(hp), maxMp(mp),
          currentMp(mp), attack(atk), defense(def), level(lvl) {}

    virtual ~Entity() = default;

    bool isAlive() const { return currentHp > 0; }
    string getName() const { return name; }
    int getCurrentHp() const { return currentHp; }
    int getMaxHp() const { return maxHp; }
    int getCurrentMp() const { return currentMp; }
    int getMaxMp() const { return maxMp; }
    int getLevel() const { return level; }

    void heal(int amount) {
        currentHp = min(currentHp + amount, maxHp);
        cout << name << " восстановил " << amount << " HP!\n";
    }

    void restoreMana(int amount) {
        currentMp = min(currentMp + amount, maxMp);
        cout << name << " восстановил " << amount << " MP!\n";
    }

    virtual int calculateDamage(RandomGenerator& rng) {
        int baseDamage = attack + rng.getInt(-5, 5);
        return max(1, baseDamage);
    }

    void takeDamage(int damage) {
        int actualDamage = max(1, damage - defense / 2);
        currentHp = max(0, currentHp - actualDamage);
        cout << name << " получил " << actualDamage << " урона! ";
        cout << "(Осталось HP: " << currentHp << "/" << maxHp << ")\n";
    }

    void displayStats() const {
        cout << "\n╔════════════════════════════════╗\n";
        cout << "  " << name << " [Уровень " << level << "]\n";
        cout << "╠════════════════════════════════╣\n";
        cout << "  HP: " << currentHp << "/" << maxHp << "\n";
        cout << "  MP: " << currentMp << "/" << maxMp << "\n";
        cout << "  Атака: " << attack << "\n";
        cout << "  Защита: " << defense << "\n";
        cout << "╚════════════════════════════════╝\n\n";
    }
};

// Класс игрока
class Player : public Entity {
private:
    int gold;
    int experience;
    vector<shared_ptr<Item>> inventory;

public:
    Player(const string& n)
        : Entity(n, 100, 50, 15, 10, 1), gold(100), experience(0) {
        inventory.push_back(make_shared<HealthPotion>());
        inventory.push_back(make_shared<ManaPotion>());
    }

    int getGold() const { return gold; }

    void addGold(int amount) {
        gold += amount;
        cout << "Получено золота: " << amount << " (Всего: " << gold << ")\n";
    }

    bool spendGold(int amount) {
        if (gold >= amount) {
            gold -= amount;
            return true;
        }
        return false;
    }

    void addExperience(int exp) {
        experience += exp;
        cout << "Получено опыта: " << exp << "\n";

        // Проверка повышения уровня
        int expNeeded = level * 100;
        if (experience >= expNeeded) {
            levelUp();
        }
    }

    void levelUp() {
        level++;
        experience = 0;
        maxHp += 20;
        currentHp = maxHp;
        maxMp += 10;
        currentMp = maxMp;
        attack += 5;
        defense += 3;

        cout << "\n★★★ ПОВЫШЕНИЕ УРОВНЯ! ★★★\n";
        cout << "Теперь вы " << level << " уровня!\n";
        cout << "Все характеристики улучшены!\n\n";
    }

    void addItem(shared_ptr<Item> item) {
        inventory.push_back(item);
        cout << "Получен предмет: " << item->getName() << "\n";
    }

    void showInventory() {
        cout << "\n═══ ИНВЕНТАРЬ ═══\n";
        if (inventory.empty()) {
            cout << "Пусто\n";
            return;
        }

        for (size_t i = 0; i < inventory.size(); i++) {
            cout << i + 1 << ". " << inventory[i]->getName()
                 << " - " << inventory[i]->getDescription() << "\n";
        }
    }

    bool useItem(int index) {
        if (index < 0 || index >= static_cast<int>(inventory.size())) {
            return false;
        }

        auto item = inventory[index];

        if (auto healthPot = dynamic_pointer_cast<HealthPotion>(item)) {
            heal(healthPot->getHealAmount());
        } else if (auto manaPot = dynamic_pointer_cast<ManaPotion>(item)) {
            restoreMana(manaPot->getManaAmount());
        }

        inventory.erase(inventory.begin() + index);
        return true;
    }

    bool canUseMagic() const { return currentMp >= 20; }

    int magicAttack(RandomGenerator& rng) {
        if (!canUseMagic()) return 0;

        currentMp -= 20;
        int damage = (attack * 2) + rng.getInt(5, 15);
        cout << name << " использует Огненный шар! (-20 MP)\n";
        return damage;
    }
};

// Класс врага
class Enemy : public Entity {
private:
    int goldReward;
    int expReward;

public:
    Enemy(const string& n, int hp, int mp, int atk, int def, int lvl, int gold, int exp)
        : Entity(n, hp, mp, atk, def, lvl), goldReward(gold), expReward(exp) {}

    int getGoldReward() const { return goldReward; }
    int getExpReward() const { return expReward; }

    static shared_ptr<Enemy> createGoblin() {
        return make_shared<Enemy>("Гоблин", 40, 0, 8, 3, 1, 30, 50);
    }

    static shared_ptr<Enemy> createOrc() {
        return make_shared<Enemy>("Орк", 70, 0, 15, 8, 2, 60, 100);
    }

    static shared_ptr<Enemy> createDragon() {
        return make_shared<Enemy>("Дракон", 150, 50, 25, 15, 5, 200, 500);
    }
};

// Игровая система боя
class BattleSystem {
private:
    RandomGenerator rng;

public:
    void battle(Player& player, shared_ptr<Enemy> enemy) {
        cout << "\n⚔️  БОЙ НАЧАЛСЯ! ⚔️\n";
        cout << "Противник: " << enemy->getName()
             << " [Уровень " << enemy->getLevel() << "]\n\n";

        while (player.isAlive() && enemy->isAlive()) {
            // Ход игрока
            cout << "\n--- ВАШ ХОД ---\n";
            cout << "1. Атака\n";
            cout << "2. Магическая атака (20 MP)\n";
            cout << "3. Использовать предмет\n";
            cout << "4. Показать статы\n";
            cout << "Выбор: ";

            int choice;
            cin >> choice;

            if (choice == 1) {
                int damage = player.calculateDamage(rng);
                cout << "\n" << player.getName() << " атакует!\n";
                enemy->takeDamage(damage);
            } else if (choice == 2) {
                if (player.canUseMagic()) {
                    int damage = player.magicAttack(rng);
                    enemy->takeDamage(damage);
                } else {
                    cout << "Недостаточно маны!\n";
                    continue;
                }
            } else if (choice == 3) {
                player.showInventory();
                cout << "Введите номер предмета (0 для отмены): ";
                int itemIndex;
                cin >> itemIndex;
                if (itemIndex > 0) {
                    if (!player.useItem(itemIndex - 1)) {
                        cout << "Неверный выбор!\n";
                    }
                }
                continue;
            } else if (choice == 4) {
                player.displayStats();
                enemy->displayStats();
                continue;
            }

            if (!enemy->isAlive()) {
                cout << "\n🎉 ПОБЕДА! " << enemy->getName() << " повержен!\n";
                player.addGold(enemy->getGoldReward());
                player.addExperience(enemy->getExpReward());
                return;
            }

            // Ход врага
            cout << "\n--- ХОД ПРОТИВНИКА ---\n";
            int enemyDamage = enemy->calculateDamage(rng);
            cout << enemy->getName() << " атакует!\n";
            player.takeDamage(enemyDamage);

            if (!player.isAlive()) {
                cout << "\n💀 ПОРАЖЕНИЕ! Вы были повержены...\n";
                return;
            }
        }
    }
};

// Главное меню игры
class Game {
private:
    Player player;
    BattleSystem battleSystem;
    RandomGenerator rng;

public:
    Game() : player("Герой") {}

    void shop() {
        cout << "\n🏪 МАГАЗИН 🏪\n";
        cout << "Ваше золото: " << player.getGold() << "\n\n";
        cout << "1. Зелье здоровья (25 золота)\n";
        cout << "2. Зелье маны (20 золота)\n";
        cout << "3. Выйти\n";
        cout << "Выбор: ";

        int choice;
        cin >> choice;

        if (choice == 1 && player.spendGold(25)) {
            player.addItem(make_shared<HealthPotion>());
        } else if (choice == 2 && player.spendGold(20)) {
            player.addItem(make_shared<ManaPotion>());
        } else if (choice != 3) {
            cout << "Недостаточно золота!\n";
        }
    }

    void run() {
        cout << "╔═══════════════════════════════════╗\n";
        cout << "║   ПРИКЛЮЧЕНИЯ ГЕРОЯ: RPG GAME   ║\n";
        cout << "╚═══════════════════════════════════╝\n\n";

        while (true) {
            cout << "\n═══ ГЛАВНОЕ МЕНЮ ═══\n";
            cout << "1. Сражаться с Гоблином\n";
            cout << "2. Сражаться с Орком\n";
            cout << "3. Сражаться с Драконом\n";
            cout << "4. Посетить магазин\n";
            cout << "5. Показать статистику\n";
            cout << "6. Показать инвентарь\n";
            cout << "7. Выйти из игры\n";
            cout << "Выбор: ";

            int choice;
            cin >> choice;

            if (choice == 1) {
                battleSystem.battle(player, Enemy::createGoblin());
            } else if (choice == 2) {
                battleSystem.battle(player, Enemy::createOrc());
            } else if (choice == 3) {
                battleSystem.battle(player, Enemy::createDragon());
            } else if (choice == 4) {
                shop();
            } else if (choice == 5) {
                player.displayStats();
            } else if (choice == 6) {
                player.showInventory();
            } else if (choice == 7) {
                cout << "\nСпасибо за игру! До встречи!\n";
                break;
            }

            if (!player.isAlive()) {
                cout << "\nИгра окончена. Вы погибли в бою.\n";
                break;
            }
        }
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}
