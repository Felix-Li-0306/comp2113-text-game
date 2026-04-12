#include "player.h"
#include <iostream>

// 辅助函数：减少状态值（饥饿/口渴）
void reduceStatus(int& value, int amount) {
    if (value > amount) {
        value -= amount;
    } else {
        value = 0;
    }
}

// 计算每日食物消耗量
int getDailyFoodConsumption(const GameState& state) {
    int aliveCount = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            aliveCount++;
        }
    }
    return aliveCount; // 每个存活角色每天消耗1单位食物
}

// 计算每日水消耗量
int getDailyWaterConsumption(const GameState& state) {
    int aliveCount = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            aliveCount++;
        }
    }
    return aliveCount; // 每个存活角色每天消耗1单位水
}

// 应用食物短缺造成的伤害
void applyStarvationDamage(GameState& state, int foodShortage) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            // 每单位短缺造成5点伤害
            state.team[i].health -= foodShortage * 5;
            
            // 防止健康值变为负数
            if (state.team[i].health <= 0) {
                state.team[i].alive = false;
                state.team[i].health = 0;
            }
        }
    }
}

// 应用缺水造成的伤害
void applyDehydrationDamage(GameState& state, int waterShortage) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            // 每单位短缺造成5点伤害
            state.team[i].health -= waterShortage * 5;
            
            // 防止健康值变为负数
            if (state.team[i].health <= 0) {
                state.team[i].alive = false;
                state.team[i].health = 0;
            }
        }
    }
}

// 更新角色生命状态（健康值检查）
void refreshCharacterVitalStatus(GameState& state) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive && state.team[i].health <= 0) {
            state.team[i].alive = false;
            state.team[i].health = 0;
        }
    }
}

// 检查是否有存活角色
bool isAnyoneAlive(const GameState& state) {
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            return true;
        }
    }
    return false;
}

// 角色状态更新核心函数
void updateCharactersDaily(GameState& state) {
    // 1. 计算存活角色数量
    const int aliveCount = getDailyFoodConsumption(state);
    
    // 如果没有人存活，游戏应该结束（但这里不设置gameOver，由主流程处理）
    if (aliveCount == 0) {
        return;
    }

    // 2. 处理食物消耗
    const int foodNeeded = aliveCount;
    if (state.inventory.food >= foodNeeded) {
        state.inventory.food -= foodNeeded;
        // 减少饥饿值
        for (int i = 0; i < state.teamSize; ++i) {
            if (state.team[i].alive) {
                reduceStatus(state.team[i].hunger, 20);
            }
        }
    } else {
        const int shortage = foodNeeded - state.inventory.food;
        state.inventory.food = 0;
        applyStarvationDamage(state, shortage);
        std::cout << "Food shortage! Everyone suffers from starvation damage.\n";
    }

    // 3. 处理水消耗
    const int waterNeeded = aliveCount;
    if (state.inventory.water >= waterNeeded) {
        state.inventory.water -= waterNeeded;
        // 减少口渴值
        for (int i = 0; i < state.teamSize; ++i) {
            if (state.team[i].alive) {
                reduceStatus(state.team[i].thirst, 20);
            }
        }
    } else {
        const int shortage = waterNeeded - state.inventory.water;
        state.inventory.water = 0;
        applyDehydrationDamage(state, shortage);
        std::cout << "Water shortage! Everyone suffers from dehydration damage.\n";
    }

    // 4. 更新角色状态
    const int statusThreshold = 150; // 状态阈值
    for (int i = 0; i < state.teamSize; ++i) {
        if (!state.team[i].alive) continue;

        // 每天增加饥饿和口渴值
        state.team[i].hunger += 10;
        state.team[i].thirst += 10;

        // 检查是否超过阈值
        if (state.team[i].hunger > statusThreshold) {
            state.team[i].health -= 20;
            state.team[i].hunger = statusThreshold;
            std::cout << state.team[i].name << " is severely injured by hunger!\n";
        }
        if (state.team[i].thirst > statusThreshold) {
            state.team[i].health -= 20;
            state.team[i].thirst = statusThreshold;
            std::cout << state.team[i].name << " is severely injured by thirst!\n";
        }
    }

    // 5. 刷新角色生命状态
    refreshCharacterVitalStatus(state);
}
