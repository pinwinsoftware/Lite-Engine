#include "EntityDefinitions.h"
#include "LevelDefinitions.h"
#include "MapLoader.h"
#include "Weapons.h"
#include "Entity.h"
#include "Game.h"
#include "main.h"

#include <fstream>

void LoadGame(const std::string& saveName) {
    std::ifstream file(saveName, std::ios::binary);

    if (!file.is_open())
        return;

    float loadedX, loadedY, loadedAngle;
    int loadedHealth, loadedAmmo;

    // Player position
    file.read(reinterpret_cast<char*>(&loadedX), sizeof(loadedX));
    file.read(reinterpret_cast<char*>(&loadedY), sizeof(loadedY));
    file.read(reinterpret_cast<char*>(&loadedAngle), sizeof(loadedAngle));

    // Player condition
    file.read(reinterpret_cast<char*>(&loadedHealth), sizeof(loadedHealth));
    file.read(reinterpret_cast<char*>(&loadedAmmo), sizeof(loadedAmmo));

    // Weapon animation
    file.read(reinterpret_cast<char*>(&GunFrame), sizeof(GunFrame));
    file.read(reinterpret_cast<char*>(&shootTimer), sizeof(shootTimer));
    file.read(reinterpret_cast<char*>(&gunFrameTimer), sizeof(gunFrameTimer));

    // Level Completion Statistics
    file.read(reinterpret_cast<char*>(&coins), sizeof(coins));
    file.read(reinterpret_cast<char*>(&totalCoins), sizeof(totalCoins));
    
    file.read(reinterpret_cast<char*>(&kills), sizeof(kills));
    file.read(reinterpret_cast<char*>(&totalEnemies), sizeof(totalEnemies));

    // Weapons owned
    file.read(reinterpret_cast<char*>(&hasWeapon), sizeof(hasWeapon));
    file.read(reinterpret_cast<char*>(&currentWeaponId), sizeof(currentWeaponId));

    // other

    file.read(reinterpret_cast<char*>(&god), sizeof(god));
    file.read(reinterpret_cast<char*>(&shoot), sizeof(shoot));
    file.read(reinterpret_cast<char*>(&noclip), sizeof(noclip));
    file.read(reinterpret_cast<char*>(&showHUD), sizeof(showHUD));
    file.read(reinterpret_cast<char*>(&isTarget), sizeof(isTarget));
    file.read(reinterpret_cast<char*>(&moveLeft), sizeof(moveLeft));
    file.read(reinterpret_cast<char*>(&turnLeft), sizeof(turnLeft));
    file.read(reinterpret_cast<char*>(&moveRight), sizeof(moveRight));
    file.read(reinterpret_cast<char*>(&turnRight), sizeof(turnRight));
    file.read(reinterpret_cast<char*>(&enableMap), sizeof(enableMap));
    file.read(reinterpret_cast<char*>(&moveForward), sizeof(moveForward));
    file.read(reinterpret_cast<char*>(&moveBackward), sizeof(moveBackward));
    file.read(reinterpret_cast<char*>(&commandRunning), sizeof(commandRunning));

    if (!file.good())
        return;

    uint32_t entityCount = 0;

    file.read(reinterpret_cast<char*>(&entityCount), sizeof(entityCount));

    if (!file.good() || entityCount > 16384)
        return;

    std::vector<Entity> loadedEntities;

    for (uint32_t i = 0; i < entityCount; i++) {

        int id;
        EntityType type;

        float ex, ey, eangle;
        int ehealth;
        EnemyState estate;

        float velocityX, velocityY, lifeTimer;

        file.read(reinterpret_cast<char*>(&id), sizeof(id));
        file.read(reinterpret_cast<char*>(&type), sizeof(type));

        file.read(reinterpret_cast<char*>(&ex), sizeof(ex));
        file.read(reinterpret_cast<char*>(&ey), sizeof(ey));
        file.read(reinterpret_cast<char*>(&eangle), sizeof(eangle));

        file.read(reinterpret_cast<char*>(&ehealth), sizeof(ehealth));

        file.read(reinterpret_cast<char*>(&estate), sizeof(estate));

        bool isFireball = false;

        file.read(reinterpret_cast<char*>(&isFireball), sizeof(isFireball));

        if (isFireball) {
            file.read(reinterpret_cast<char*>(&velocityX), sizeof(velocityX));
            file.read(reinterpret_cast<char*>(&velocityY), sizeof(velocityY));
            file.read(reinterpret_cast<char*>(&lifeTimer), sizeof(lifeTimer));
        }
        else {
            velocityX = 0.0f;
            velocityY = 0.0f;
            lifeTimer = 0.0f;
        }

        if (!file.good())
            return;

        Entity e(type, ex, ey);

        e.id = id;
        e.angle = eangle;
        e.health = ehealth;

        // Restore entity definition
        const EntityDefinition* entityDef = FindEntityDefinition(id);

        if (entityDef) {

            e.w = entityDef->width;
            e.h = entityDef->height;
            e.speed = entityDef->speed;

            if (entityDef->ranged)
                e.enemyClass = EnemyClass::RANGED;
            else
                e.enemyClass = EnemyClass::MELEE;

            switch (type) {

            case EntityType::ENEMY:
                SetEnemyState(e, estate);
                break;

            case EntityType::CORPSE:
                e.sprite = entityDef->death;
                break;

            case EntityType::FIREBALL:
                e.sprite = entityDef->rangedAttack.spriteData;
                break;

            default:
                e.sprite = entityDef->idle;
                break;
            }
        }

        loadedEntities.push_back(e);
    }

    uint32_t nameLength = 0;
    file.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));

    if (!file.good() || nameLength == 0 || nameLength > 256)
        return;

    std::string loadedLevel(nameLength, '\0');

    file.read(&loadedLevel[0], nameLength);

    if (!file.good())
        return;

    const LevelDefinition* definition = FindLevelDefinition(loadedLevel);

    if (!definition)
        return;

    if (!LoadMapFromLED(ledDirectory, definition->mapFile))
        return;

    entities = std::move(loadedEntities);

    x = loadedX;
    y = loadedY;
    angle = loadedAngle;

    health = loadedHealth;
    ammo = loadedAmmo;

    currentLevelName = loadedLevel;
}