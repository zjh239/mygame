//
module;
#include <functional>
#include <vector>

export module core.scenebus;

export enum class SceneID {
    Menu,
    City,
    Field,
    Exit
};

export class SceneBus{
    std::vector<std::function<void(SceneID)>> sceneListeners;
public:
    // Game registers callback
    void bind(std::function<void(SceneID)> cb) {
        sceneListeners.push_back(std::move(cb));
    }

    // Scenes trigger scene change
    void emitSignal(SceneID id) {
        for (auto &cb : sceneListeners) {
            cb(id);
        }
    }

};
