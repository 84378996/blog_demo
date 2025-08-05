#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstdint>

class GameObject {
protected:
    int id;
    std::string name;
    float x, y;
    uint32_t flags{};

public:
    GameObject(int id, const std::string& name, float x = 0, float y = 0)
        : id(id), name(name), x(x), y(y) {
    }

    virtual void Update(uint32_t delta) = 0;

    virtual void Render() const {
        std::cout << "[GameObject] ID: " << id << ", Name: " << name
            << ", Position: (" << x << ", " << y << ")\n";
    }

    void Move(float dx, float dy) {
        x += dx;
        y += dy;
    }
};

class Character : public GameObject {
protected:
    uint32_t health{};
    uint32_t mana{};
    uint32_t damage{};
    int32_t speed{};
    uint32_t health_max{};
    uint32_t mana_max{};
    uint32_t damage_max{};
    int32_t define{};
    uint32_t define_max{};
    uint32_t modelid{};
    int16_t current_model_id{};
    uint8_t gender{};
    uint8_t level{};
    uint16_t map_id{};

public:
    Character(int id, const std::string& name)
        : GameObject(id, name) {
    }

    virtual void Update(uint32_t delta) override {
        // game logic
        if (mana < mana_max) mana += 1;
    }

    void TakeDamage(uint32_t dmg) {
        int effective = static_cast<int>(dmg) - define;
        if (effective < 0) effective = 0;
        health = (effective > health) ? 0 : health - effective;
        std::cout << name << " takes " << effective << " damage, HP: " << health << "/" << health_max << "\n";
    }

    void Attack(Character* target) {
        if (target) {
            std::cout << name << " attacks " << target->name << "!\n";
            target->TakeDamage(damage);
        }
    }
};

class Player : public Character {
private:
    int32_t experience{};
    int32_t nextLevelExp{ 100 };
    uint8_t race{};
    uint32_t money{};
    uint8_t direction{};
    uint8_t online{};
    uint32_t totaltime{};
    uint32_t leveltime{};
    uint32_t logout_time{};
    uint32_t pk{};
    uint8_t pet_count{};
    uint32_t pet_id{};
    uint16_t dungeon_point{};
    uint32_t flutters{};
    uint16_t todayflutters{};
    uint16_t yestodayflutters{};
    std::string creation_date;
    std::string delete_date;
    uint16_t title_id{};
    uint16_t hpoint{}, mpoint{}, apoint{}, spoint{}, remainpoint{};
    uint32_t popularity{};
    uint16_t vigor{};
    uint16_t power{};
    uint32_t pcid{};

public:
    Player(int id, const std::string& name) : Character(id, name) {
        health = health_max = 100;
        mana = mana_max = 50;
        damage = damage_max = 10;
        define = 5;
    }

    void GainExp(int32_t exp) {
        experience += exp;
        std::cout << name << " gains " << exp << " EXP\n";
        if (experience >= nextLevelExp) LevelUp();
    }

    void LevelUp() {
        experience -= nextLevelExp;
        level++;
        nextLevelExp += 50;
        health_max += 10;
        mana_max += 5;
        damage_max += 2;
        health = health_max;
        mana = mana_max;
        std::cout << name << " leveled up! Now level " << static_cast<int>(level) << "\n";
    }

    void Update(uint32_t delta) override {
        totaltime += delta;
        leveltime += delta;
        Character::Update(delta);
    }
};

class Enemy : public Character {
private:
    std::string aiType;

public:
    Enemy(int id, const std::string& name, const std::string& ai = "aggressive")
        : Character(id, name), aiType(ai) {
        health = health_max = 80;
        mana = mana_max = 30;
        damage = damage_max = 8;
        define = 3;
    }

    void Update(uint32_t delta) override {
        std::cout << name << " (AI: " << aiType << ") is acting...\n";
    }
};

class NPC : public Character {
private:
    std::vector<std::string> dialogue;

public:
    NPC(int id, const std::string& name) : Character(id, name) {
        health = 1;
        damage = 0;
    }

    void AddDialogue(const std::string& line) {
        dialogue.push_back(line);
    }

    void Talk() const {
        for (const auto& line : dialogue) {
            std::cout << name << " says: " << line << "\n";
        }
    }

    void Update(uint32_t delta) override {
        // NPC empty logic
    }
};

class Pet : public Character {
private:
    Character* owner;
    uint8_t jin{}, mu{}, shui{}, huo{}, tu{};

public:
    Pet(int id, const std::string& name, Character* owner)
        : Character(id, name), owner(owner) {
        health = health_max = 60;
        damage = damage_max = 6;
        define = 2;
    }

    void Update(uint32_t delta) override {
        if (owner) {
            std::cout << name << " is following " << owner->getName() << "\n";
        }
    }
};

// Test main
int main() {
    Player p1(1, "Hero");
    Enemy e1(2, "Goblin");
    NPC npc1(3, "Villager");
    Pet pet1(4, "Doggo", &p1);

    npc1.AddDialogue("Hello, brave warrior.");

    p1.Render();
    e1.Render();
    npc1.Talk();

    p1.Attack(&e1);
    e1.Update(1000);
    p1.GainExp(120);

    pet1.Update(1000);
    return 0;
}
