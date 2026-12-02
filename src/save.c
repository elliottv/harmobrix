#include "save.h"
#include <string.h>

void SaveGameData(GameState *state)
{
    SaveData data = {
        .hiscore = state->hiscore,
        .score = state->score,
        .level = state->level,
        .lives = state->lives};

    SaveFileData("save.dat", &data, sizeof(SaveData));
}

void LoadGameData(GameState *state)
{
    int dataSize = sizeof(SaveData);
    unsigned char *fileData = NULL;
    SaveData data;

    fileData = LoadFileData("save.dat", &dataSize);

    if (fileData == NULL || dataSize < sizeof(SaveData))
    {
        state->hiscore = 0;
        state->level = 1;
        state->score = 0;
        state->lives = BASE_LIVES;

        return;
    }

    memcpy(&data, fileData, sizeof(SaveData));
    state->hiscore = data.hiscore;
    state->level = data.level < 1 ? 1 : data.level;
    state->score = data.score;
    state->lives = data.lives < 1 ? 1 : data.lives;

    UnloadFileData(fileData);
}