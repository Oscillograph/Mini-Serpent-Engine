#ifndef DUNGEONTRIS_AUTOBATTLER_GAME_DATA_H
#define DUNGEONTRIS_AUTOBATTLER_GAME_DATA_H

#include <dungeontris/game-fwd.h>
#include <dungeontris/data-loader.h>

// globals
namespace DTetris
{    
    // ****************************************************************************************** //
    //                             General Game Types and Constants
    // ****************************************************************************************** //
    inline TetriminoTemplate::TetriminoTemplate(const std::vector<int>& data)
    {
        block = data;
    }
        
    
    inline GameDB& InitGameData()
    {
        static GameDB gameDB;
        gameDB.level_max = 3;
        
        LoadWeapons(gameDB);

        for (size_t i = 0; i < gameDB.weapons.size(); ++i)
        {
            if (gameDB.weapons[i].shop)
            {
                gameDB.weapons_shop.push_back(&(gameDB.weapons[i]));
            }
        }

        LoadArmors(gameDB);
        LoadTraits(gameDB);

        for (auto it = gameDB.traits.begin(); it != gameDB.traits.end(); ++it)
        {
            if (it->second.shop)
            {
                gameDB.traits_shop.push_back(&(it->second));
            }
        }

        LoadDamageTypes(gameDB);
        LoadClasses(gameDB);
        // TODO: split character set into categories by level
        LoadCharacters(gameDB);

        for (size_t i = 0; i < gameDB.characters.size(); ++i)
        {
            if (gameDB.characters[i].boss)
            {
                gameDB.characters_bosses_by_level[gameDB.characters[i].level].push_back(&(gameDB.characters[i]));
                gameDB.characters_bosses.push_back(&(gameDB.characters[i]));
            } else {
                gameDB.characters_normal_by_level[gameDB.characters[i].level].push_back(&(gameDB.characters[i]));
                gameDB.characters_normal.push_back(&(gameDB.characters[i]));
            }
        }

        return gameDB;
    }
    
    inline TetriminoTemplatesDB& InitTetriminoDB()
    {
        static TetriminoTemplatesDB tetriminoDB;
        // empty block
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 0, 0, 0,
            0, 0, 0, 0,
            0, 0, 0, 0,
            0, 0, 0, 0
        }));
        // classic mode
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 0, 0,
            0, 1, 1, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 1, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 0, 0, 0,
            0, 1, 1, 0,
            0, 1, 1, 0,
            0, 0, 0, 0
        }));            
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 1, 0,
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 1, 1, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 0, 0,
            0, 1, 1, 0,
            0, 0, 1, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 0, 1, 0,
            0, 1, 1, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        // brick game mode
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 0, 0, 0,
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 0, 0, 0,
            0, 1, 1, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            1, 0, 1, 0,
            1, 1, 1, 0,
            0, 0, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            1, 1, 1, 0,
            0, 1, 0, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 1, 0,
            0, 1, 0, 0,
            1, 1, 0, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            1, 1, 0, 0,
            0, 1, 0, 0,
            0, 1, 1, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 0, 1, 0,
            0, 0, 1, 0,
            1, 1, 1, 0,
            0, 0, 0, 0
        }));
        tetriminoDB.data.push_back(TetriminoTemplate({
            0, 1, 0, 0,
            1, 1, 1, 0,
            0, 1, 0, 0,
            0, 0, 0, 0
        }));
        
        return tetriminoDB;
    }
}

#endif
