#pragma once

#include "interactable_interpreter.hpp"
#include "interpreter.hpp"
#include "mad_data.hpp"
#include "engine_interpreter.hpp"
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

struct StateKey{
    std::string levelPath;
    int id;
    bool operator==(const StateKey& o) const { return levelPath == o.levelPath && id == o.id; }
};

struct StateKeyHash{
    size_t operator()(const StateKey& k) const
    {
        return std::hash<std::string>()(k.levelPath) ^ (std::hash<int>()(k.id) << 1);
    }
};

class MadLoader{
    public:
    void FLoad(const char* madfile, bool restoreState = true); // File Load

    // dialogue passthrough
    const std::vector<DialogueData>& getDialogueBlocks() const;
    void startDialogue(int id, int rectIndex = -1);
    //void advanceDialogue();
    void advanceDialogue(int chosenNext = -1); // for dialogue options
    const DialogueData* currentDialogue() const;
    bool dialogueRunning() const;
    std::string buildRaw(const DialogueData& data) const;
    bool hasFiredRect(int id, int rectIndex) const;

    void saveDialogueState(FILE* f);
    void loadDialogueState(FILE* f);

    // interactable passthroughs
    const std::vector<SwitcherData>& getSwitchers() const;
    bool getSwitcherState(int id) const;
    void setSwitcherState(int id, bool value);

    const std::vector<MoveableData>& getMoveables() const;
    int getMoveableDestIndex(int id) const;
    void setMoveableDestIndex(int id, int destIndex);
    bool isMoveableSolved(int id) const;
    
    void saveInteractableState(FILE* f);
    void loadInteractableState(FILE* f);
    
    void syncToMaster();

    void clearMovableState(const char* path);

    private:
    Interpreter core_interp;
    DialogueInterpreter dialogue_interp;
    InteractableInterpreter interact_interp;

    std::vector<DialogueData> d_data;
    std::vector<SwitcherData> switcher_data;
    std::vector<MoveableData> moveable_data;

    std::unordered_map<StateKey, bool, StateKeyHash> masterSwitcherState;
    std::unordered_map<StateKey, int, StateKeyHash> masterMoveableState;
    std::unordered_map<StateKey, std::vector<bool>, StateKeyHash> masterFiredRects;
    std::string currentLevelPath;

    void convertDialogueData();
    void convertInteractableData();
};