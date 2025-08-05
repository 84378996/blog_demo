#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <cstdint>

// base components, used by all entities
struct TransformComponent {
    float x = 0, y = 0;
};

struct StatsComponent {
    uint32_t health = 0;
    uint32_t mana = 0;
    uint32_t damage = 0;
    uint32_t define = 0; 
    uint32_t health_max = 0;
    uint32_t mana_max = 0;
    uint32_t damage_max = 0;
    // ... other data fields
};

struct IdentifyComponent {
    int id;
    std::string name;
};

struct PlayerStatsComponent {
    int32_t experience = 0;
    int32_t nextLevelExp = 100;
    uint8_t level = 1;
    // ... other data fields
};

struct EnemyComponent {
    std::string aiType;
};

struct DialogueComponent {
    std::vector<std::string> dialogue;
};

struct OwnerComponent {
    int ownerId;
};

using Entity = int;

// ComponentManager, used to store components
class ComponentManager {
public:
    std::unordered_map<Entity, TransformComponent> transformComponents;
    std::unordered_map<Entity, StatsComponent> statsComponents;
    std::unordered_map<Entity, IdentifyComponent> identifyComponents;
    std::unordered_map<Entity, PlayerStatsComponent> playerStatsComponents;
    std::unordered_map<Entity, EnemyComponent> enemyComponents;
    std::unordered_map<Entity, DialogueComponent> dialogueComponents;
    std::unordered_map<Entity, OwnerComponent> ownerComponents;

    // ... additional or removed components
};

// System, contains logic for a specific aspect of the game
class System {
protected:
    ComponentManager& cm;
public:
    System(ComponentManager& mgr) : cm(mgr) {}
    virtual void Update(uint32_t delta) = 0;
};

class CharacterUpdateSystem : public System {
public:
    CharacterUpdateSystem(ComponentManager& mgr) : System(mgr) {}
    void Update(uint32_t delta) override {
        for (auto& pair : cm.statsComponents) {
            Entity entity = pair.first;
            StatsComponent& stats = pair.second;
         
            if (stats.mana < stats.mana_max) {
                stats.mana += 1;
            }
        }
    }
};

class PlayerUpdateSystem : public System {
public:
    PlayerUpdateSystem(ComponentManager& mgr) : System(mgr) {}
    void Update(uint32_t delta) override {
        for (auto& pair : cm.playerStatsComponents) {
            Entity entity = pair.first;
            PlayerStatsComponent& playerStats = pair.second;
            // ... 
        }
    }

    // Player-specific functions, here they are made public methods for the sake of example
    void GainExp(Entity entity, int32_t exp) {
        if (cm.playerStatsComponents.count(entity)) {
            auto& playerStats = cm.playerStatsComponents.at(entity);
            playerStats.experience += exp;
            std::cout << cm.identifyComponents.at(entity).name << " gains " << exp << " EXP\n";
            if (playerStats.experience >= playerStats.nextLevelExp) {
                LevelUp(entity);
            }
        }
    }

    void LevelUp(Entity entity) {
        if (cm.playerStatsComponents.count(entity) && cm.statsComponents.count(entity)) {
            auto& playerStats = cm.playerStatsComponents.at(entity);
            auto& stats = cm.statsComponents.at(entity);

            playerStats.experience -= playerStats.nextLevelExp;
            playerStats.level++;
            playerStats.nextLevelExp += 50;
            stats.health_max += 10;
            stats.mana_max += 5;
            stats.damage_max += 2;
            stats.health = stats.health_max;
            stats.mana = stats.mana_max;
            std::cout << cm.identifyComponents.at(entity).name << " leveled up! Now level " << static_cast<int>(playerStats.level) << "\n";
        }
    }
};

class CombatSystem : public System {
public:
    CombatSystem(ComponentManager& mgr) : System(mgr) {}
    void Update(uint32_t delta) override {
        // ... Combat logic, such as handling bullets, collisions, etc.
    }

    void Attack(Entity attacker, Entity target) {
        if (cm.identifyComponents.count(attacker) && cm.identifyComponents.count(target) &&
            cm.statsComponents.count(attacker) && cm.statsComponents.count(target)) {

            auto& attackerIdentify = cm.identifyComponents.at(attacker);
            auto& targetIdentify = cm.identifyComponents.at(target);
            auto& attackerStats = cm.statsComponents.at(attacker);
            auto& targetStats = cm.statsComponents.at(target);

            std::cout << attackerIdentify.name << " attacks " << targetIdentify.name << "!\n";
            TakeDamage(target, attackerStats.damage);
        }
    }

    void TakeDamage(Entity entity, uint32_t dmg) {
        if (cm.statsComponents.count(entity) && cm.identifyComponents.count(entity)) {
            auto& stats = cm.statsComponents.at(entity);
            auto& identify = cm.identifyComponents.at(entity);
            int effective_dmg = static_cast<int>(dmg) - stats.define;
            if (effective_dmg < 0) effective_dmg = 0;
            stats.health = (effective_dmg > stats.health) ? 0 : stats.health - effective_dmg;
            std::cout << identify.name << " takes " << effective_dmg << " damage, HP: " << stats.health << "/" << stats.health_max << "\n";
        }
    }
};

class RenderSystem : public System {
public:
    RenderSystem(ComponentManager& mgr) : System(mgr) {}
    void Update(uint32_t delta) override {
        // Render all entities that have a Transform and an Identify component
        for (const auto& pair : cm.transformComponents) {
            Entity entity = pair.first;
            if (cm.identifyComponents.count(entity)) {
                const auto& transform = pair.second;
                const auto& identify = cm.identifyComponents.at(entity);
                std::cout << "[Entity] ID: " << identify.id << ", Name: " << identify.name
                    << ", Position: (" << transform.x << ", " << transform.y << ")\n";
            }
        }
    }
};

class AISystem : public System {
public:
    AISystem(ComponentManager& mgr) : System(mgr) {}
    void Update(uint32_t delta) override {
        // Iterate over all entities that have an EnemyComponent
        for (const auto& pair : cm.enemyComponents) {
            Entity entity = pair.first;
            const auto& enemy = pair.second;
            if (cm.identifyComponents.count(entity)) {
                const auto& identify = cm.identifyComponents.at(entity);
                std::cout << identify.name << " (AI: " << enemy.aiType << ") is acting...\n";
            }
        }
    }
};

class DialogueSystem : public System {
public:
    DialogueSystem(ComponentManager& mgr) : System(mgr) {}
    void Talk(Entity entity) {
        if (cm.dialogueComponents.count(entity) && cm.identifyComponents.count(entity)) {
            const auto& dialogue = cm.dialogueComponents.at(entity);
            const auto& identify = cm.identifyComponents.at(entity);
            for (const auto& line : dialogue.dialogue) {
                std::cout << identify.name << " says: " << line << "\n";
            }
        }
    }
};

class PetSystem : public System {
public:
    PetSystem(ComponentManager& mgr) : System(mgr) {}
    void Update(uint32_t delta) override {
        // Iterate over all entities that have an OwnerComponent
        for (const auto& pair : cm.ownerComponents) {
            Entity petEntity = pair.first;
            const auto& owner = pair.second;
            if (cm.identifyComponents.count(petEntity) && cm.identifyComponents.count(owner.ownerId)) {
                const auto& petIdentify = cm.identifyComponents.at(petEntity);
                const auto& ownerIdentify = cm.identifyComponents.at(owner.ownerId);
                std::cout << petIdentify.name << " is following " << ownerIdentify.name << "\n";
            }
        }
    }
};

int main() {
    ComponentManager cm;

    // Create an entity ID counter
    int nextEntityId = 1;
    auto createEntity = [&nextEntityId]() { return nextEntityId++; };

    // Creating a Player Entity
    Entity playerEntity = createEntity();
    cm.identifyComponents[playerEntity] = { playerEntity, "Hero" };
    cm.transformComponents[playerEntity] = { 0, 0 };
    cm.statsComponents[playerEntity] = { 100, 50, 10, 5, 100, 50, 10 };
    cm.playerStatsComponents[playerEntity] = {};

    // Creating an Enemy Entity
    Entity enemyEntity = createEntity();
    cm.identifyComponents[enemyEntity] = { enemyEntity, "Goblin" };
    cm.transformComponents[enemyEntity] = { 5, 5 };
    cm.statsComponents[enemyEntity] = { 80, 30, 8, 3, 80, 30, 8 };
    cm.enemyComponents[enemyEntity] = { "aggressive" };

    // Creating a NPC Entity
    Entity npcEntity = createEntity();
    cm.identifyComponents[npcEntity] = { npcEntity, "Villager" };
    cm.transformComponents[npcEntity] = { 10, 10 };
    cm.statsComponents[npcEntity] = { 1, 0, 0, 0, 1, 0, 0 };
    cm.dialogueComponents[npcEntity].dialogue.push_back("Hello, brave warrior.");

    // Creating a Pet Entity
    Entity petEntity = createEntity();
    cm.identifyComponents[petEntity] = { petEntity, "Doggo" };
    cm.transformComponents[petEntity] = { 0, 0 };
    cm.statsComponents[petEntity] = { 60, 0, 6, 2, 60, 0, 6 };
    cm.ownerComponents[petEntity].ownerId = playerEntity;

    // initialize systems
    PlayerUpdateSystem playerSystem(cm);
    CombatSystem combatSystem(cm);
    RenderSystem renderSystem(cm);
    DialogueSystem dialogueSystem(cm);
    AISystem aiSystem(cm);
    PetSystem petSystem(cm);

    // Execution Logic
    std::cout << "--- Initial State ---\n";
    renderSystem.Update(0);
    dialogueSystem.Talk(npcEntity);

    std::cout << "\n--- In-game actions ---\n";
    combatSystem.Attack(playerEntity, enemyEntity);
    aiSystem.Update(1000); 
    playerSystem.GainExp(playerEntity, 120);
    petSystem.Update(1000); 

    return 0;
}