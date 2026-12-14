#ifndef DUNGEONTRIS_AUTOBATTLER_LAYERS_H
#define DUNGEONTRIS_AUTOBATTLER_LAYERS_H

#include <dungeontris/game-fwd.h>
#include <dungeontris/gamestates.h>
#include <dungeontris/gui.h>

#include <mse/systems/windows/layers/layer.h>
#include <mse/systems/windows/layers/layer_manager.h>
#include <mse/systems/windows/layers/gui/gui.h>
#include <mse/systems/windows/layers/gui/items/checkbox.h>
#include <mse/systems/resources/resource_manager.h>
#include <mse/systems/canban.h>
#include <mse/systems/application/application.h>

// ********************************************************************************************** //
//                                    LAYERS (to render things)
// ********************************************************************************************** //

void GameLogo(mse::Layer* layer);

class IntroUILayer : public mse::Layer
{
public:
    IntroUILayer();
    ~IntroUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
    
    mse::gui::Text* text = nullptr;
    int counterBackup = 0;
};

class MainMenuUILayer : public mse::Layer
{
public:
    MainMenuUILayer();
    ~MainMenuUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class CharacterCreateUILayer : public mse::Layer
{
public:
    CharacterCreateUILayer();
    ~CharacterCreateUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
    
    mse::gui::HintWithCaption* classTraitHint = nullptr;

    mse::gui::Image* classAvatarPreviewImage = nullptr;

    mse::gui::Text* classNameTextBox = nullptr;
    mse::gui::Text* classStatsTextBox = nullptr;
    mse::gui::Text* classStatsValuesBox = nullptr;
    mse::gui::Text* classTraitTextBox = nullptr;
    mse::gui::Text* classTipsBox = nullptr;

    mse::gui::Checkbox* hardcoreTetrisMod = nullptr;

    void ChooseClass(DTetris::Classes classChosen);
    void UpdateClassStats();
    void UpdateClassTips();
};

class CharacterLoadUILayer : public mse::Layer
{
public:
    CharacterLoadUILayer();
    ~CharacterLoadUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class CharacterSaveUILayer : public mse::Layer
{
public:
    CharacterSaveUILayer();
    ~CharacterSaveUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class CharacterUpdateUILayer : public mse::Layer
{
public:
    CharacterUpdateUILayer();
    ~CharacterUpdateUILayer();

    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;

    mse::gui::Text* classNameTextBox = nullptr;
    mse::gui::Text* classStatsTextBox = nullptr;
    mse::gui::Text* classStatsValuesBox = nullptr;
    mse::gui::Text* treasuresValueTextBox = nullptr;

    mse::gui::Image* slotAImage = nullptr;
    mse::gui::Image* slotBImage = nullptr;
    mse::gui::Image* slotCImage = nullptr;
    mse::gui::Button* slotABtn = nullptr;
    mse::gui::Button* slotBBtn = nullptr;
    mse::gui::Button* slotCBtn = nullptr;
    mse::gui::HintWithCaption* slotAHint = nullptr;
    mse::gui::HintWithCaption* slotBHint = nullptr;
    mse::gui::HintWithCaption* slotCHint = nullptr;
    mse::gui::Button* levelUpBtn = nullptr;

    mse::gui::Image* characterImage = nullptr;
    mse::gui::Image* weaponImage = nullptr;
    mse::gui::Image* headSpecialImage = nullptr;

    mse::gui::Button* backToMenuBtn = nullptr;
    mse::gui::Button* nextBattleBtn = nullptr;

    mse::gui::Button* keepSameWeaponBtn = nullptr;
    mse::gui::Button* pickDroppedWeaponBtn = nullptr;

    mse::gui::Text* statsBox = nullptr;
    bool changeMade = false;


    int shopSlot = 0; // 1 - weapon or trait; 2 - trait; 3 - trait
    mse::Layer* shopLayer = nullptr;

    void RecalculateCharacter();
    void UpdateCharacterStatsBox();
};

class ShopUILayer : public mse::Layer
{
public:
    ShopUILayer();
    ~ShopUILayer();

    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class ShopWeaponsUILayer : public mse::Layer
{
public:
    ShopWeaponsUILayer();
    ~ShopWeaponsUILayer();

    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;

    mse::gui::Button* closeBtn = nullptr;

    std::vector<mse::gui::StoreItem*> weaponsGUIElements = {};
    std::vector<mse::gui::HintWithCaption*> weaponsHintsGUIElements = {};
    // std::vector<mse::gui::Hint*> weaponsHintsGUIElements = {};
};

void PickTrait(DTetris::Traits trait, mse::Layer* layer = nullptr);
void PickWeapon(size_t weaponID, mse::Layer* layer = nullptr);

class ShopTraitsUILayer : public mse::Layer
{
public:
    ShopTraitsUILayer();
    ~ShopTraitsUILayer();

    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;

    mse::gui::Button* closeBtn = nullptr;

    std::vector<mse::gui::StoreItem*> traitsGUIElements = {};
    std::vector<mse::gui::HintWithCaption*> traitsHintsGUIElements = {};
    // std::vector<mse::gui::Hint*> traitsHintsGUIElements = {};
};

class WinnerUILayer : public mse::Layer
{
public:
    WinnerUILayer();
    ~WinnerUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class GameOverUILayer : public mse::Layer
{
public:
    GameOverUILayer();
    ~GameOverUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class HighscoresUILayer : public mse::Layer
{
public:
    HighscoresUILayer();
    ~HighscoresUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class CreditsUILayer : public mse::Layer
{
public:
    CreditsUILayer();
    ~CreditsUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class ExitUILayer : public mse::Layer
{
public:
    ExitUILayer();
    ~ExitUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

class ArenaUILayer : public mse::Layer
{
public:
    ArenaUILayer();
    ~ArenaUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
    
//    mse::gui::Text* messageLog = nullptr;
    mse::gui::Button* nextBtn = nullptr;
    mse::gui::Text* npcLife = nullptr;
    mse::gui::Text* playerLife = nullptr;
    mse::gui::TetrisMapGUI* tetrisMapGUI = nullptr;

    mse::gui::Text* npcStatsEnd = nullptr;
    mse::gui::Text* npcStatsStr = nullptr;
    mse::gui::Text* npcStatsAgi = nullptr;
    mse::gui::Text* blocksAttack = nullptr;
    mse::gui::Text* blocksDefense = nullptr;
    mse::gui::Text* blocksHealing = nullptr;
    mse::gui::Text* blocksTreasure = nullptr;
    mse::gui::Text* turnNumber = nullptr;

    mse::gui::Text* winMessage = nullptr;
    mse::gui::Text* pauseMessage = nullptr;
    mse::gui::Text* gameOverMessage = nullptr;
};

class SettingsUILayer : public mse::Layer
{
public:
    SettingsUILayer();
    ~SettingsUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
    
    mse::gui::HSlider* musicVolumeSlider = nullptr;
    mse::gui::HSlider* soundsVolumeSlider = nullptr;
};

class SimpleUILayer : public mse::Layer
{
public:
    SimpleUILayer();
    ~SimpleUILayer();
    
    virtual void OnInit() override;
    virtual void OnUpdate(mse::TimeType t = 0) override;
};

#endif
