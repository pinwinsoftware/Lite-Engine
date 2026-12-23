#include <fstream>
#include <string>
#include <cstdint>
#include <windows.h>

#include "Weapons.h"
#include "Entity.h"
#include "Game.h"
#include "main.h"

void SaveGame(const std::string& saveName) {

    std::string path = saveName.empty()
        ? "saves/save.dat"
        : saveName;

    // Validate before opening the file
    if (currentLevelName.empty() || currentLevelName.size() > 256)
        return;

    if (entities.size() > 16384)
        return;

    // Create default saves directory if necessary
    if (path == "saves/save.dat") {
        if (!CreateDirectoryA("saves", NULL) &&
            GetLastError() != ERROR_ALREADY_EXISTS) {
            return;
        }
    }

    std::ofstream file(path, std::ios::binary);

    if (!file.is_open())
        return;

    file.write(reinterpret_cast<const char*>(&x), sizeof(x));
    file.write(reinterpret_cast<const char*>(&y), sizeof(y));
    file.write(reinterpret_cast<const char*>(&angle), sizeof(angle));

    file.write(reinterpret_cast<const char*>(&health), sizeof(health));
    file.write(reinterpret_cast<const char*>(&ammo), sizeof(ammo));

    file.write(reinterpret_cast<const char*>(&GunFrame), sizeof(GunFrame));
    file.write(reinterpret_cast<const char*>(&shootTimer), sizeof(shootTimer));
    file.write(reinterpret_cast<const char*>(&gunFrameTimer), sizeof(gunFrameTimer));

    file.write(reinterpret_cast<const char*>(&coins), sizeof(coins));
    file.write(reinterpret_cast<const char*>(&totalCoins), sizeof(totalCoins));

    file.write(reinterpret_cast<const char*>(&kills), sizeof(kills));
    file.write(reinterpret_cast<const char*>(&totalEnemies), sizeof(totalEnemies));

    file.write(reinterpret_cast<const char*>(&hasWeapon), sizeof(hasWeapon));
    file.write(reinterpret_cast<const char*>(&currentWeaponId), sizeof(currentWeaponId));

    file.write(reinterpret_cast<const char*>(&god), sizeof(god));
    file.write(reinterpret_cast<const char*>(&shoot), sizeof(shoot));
    file.write(reinterpret_cast<const char*>(&noclip), sizeof(noclip));
    file.write(reinterpret_cast<const char*>(&showHUD), sizeof(showHUD));
    file.write(reinterpret_cast<const char*>(&isTarget), sizeof(isTarget));
    file.write(reinterpret_cast<const char*>(&moveLeft), sizeof(moveLeft));
    file.write(reinterpret_cast<const char*>(&turnLeft), sizeof(turnLeft));
    file.write(reinterpret_cast<const char*>(&moveRight), sizeof(moveRight));
    file.write(reinterpret_cast<const char*>(&turnRight), sizeof(turnRight));
    file.write(reinterpret_cast<const char*>(&enableMap), sizeof(enableMap));
    file.write(reinterpret_cast<const char*>(&moveForward), sizeof(moveForward));
    file.write(reinterpret_cast<const char*>(&moveBackward), sizeof(moveBackward));
    file.write(reinterpret_cast<const char*>(&commandRunning), sizeof(commandRunning));

    uint32_t entityCount = static_cast<uint32_t>(entities.size());

    file.write(reinterpret_cast<const char*>(&entityCount), sizeof(entityCount));

    for (const auto& e : entities) {

        file.write(reinterpret_cast<const char*>(&e.id), sizeof(e.id));
        file.write(reinterpret_cast<const char*>(&e.type), sizeof(e.type));

        file.write(reinterpret_cast<const char*>(&e.x), sizeof(e.x));
        file.write(reinterpret_cast<const char*>(&e.y), sizeof(e.y));
        file.write(reinterpret_cast<const char*>(&e.angle), sizeof(e.angle));

        file.write(reinterpret_cast<const char*>(&e.health), sizeof(e.health));
        file.write(reinterpret_cast<const char*>(&e.state), sizeof(e.state));

        bool isFireball = (e.type == EntityType::FIREBALL);

        file.write(reinterpret_cast<const char*>(&isFireball), sizeof(isFireball));

        if (isFireball) {
            file.write(reinterpret_cast<const char*>(&e.velocityX), sizeof(e.velocityX));
            file.write(reinterpret_cast<const char*>(&e.velocityY), sizeof(e.velocityY));
            file.write(reinterpret_cast<const char*>(&e.lifeTimer), sizeof(e.lifeTimer));
        }
    }

    uint32_t nameLength = static_cast<uint32_t>(currentLevelName.size());

    file.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
    file.write(currentLevelName.data(), nameLength);

    if (!file.good()) {
        return;
    }

    file.close();
}