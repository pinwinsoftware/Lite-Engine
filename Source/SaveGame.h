#pragma once

struct EntitySave {
    int id;
    EntityType type;

    float x;
    float y;
    float angle;

    int health;
    EnemyState state;
};

void SaveGame(const std::string& saveName = "saves/save.dat");