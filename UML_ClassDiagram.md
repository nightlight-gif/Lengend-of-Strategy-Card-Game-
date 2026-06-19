# 最差卡牌遊戲 - UML 類圖

```mermaid
graph TD
    subgraph Enums["列舉定義"]
        Tag["Tag<br/>None,A,B,Any"]
        CardEffect["CardEffect<br/>40+ Effects"]
        CardID["CardID<br/>0-40 IDs (41 cards)"]
        ClassType["ClassType<br/>WARRIOR,MAGE,ROGUE"]
        PlayResult["PlayResult<br/>SUCCESS,FAILURE,FORCED_END"]
        BattleState["BattleState<br/>6 States"]
        EpicBuffType["EpicBuffType<br/>11 Buffs"]
    end

    subgraph CardSys["卡牌系統"]
        Card["Card<br/>id, name, tag<br/>atk, def, effect"]
        CardDB["CardDatabase<br/>Static Repository<br/>Validation System"]
        Card -->|uses| Tag
        Card -->|uses| CardEffect
        Card -->|uses| CardID
        CardDB -->|manages| Card
    end

    subgraph PlayerSys["玩家系統"]
        Player["Player<br/>Abstract Base<br/>HP, ATK, DEF<br/>Hand, Deck, DiscardPile"]
        Warrior["warrior<br/>Inherits Player<br/>Combo System<br/>Coin Mechanic<br/>Card Effects"]
        Player -->|inherited by| Warrior
        Warrior -->|uses| Tag
        Warrior -->|uses| CardEffect
    end

    subgraph EnemySys["敵人系統"]
        Opponent["Opponent<br/>Abstract Base<br/>takeDamage / ExecuteTurn<br/>ResetForNextTurn"]
        Monster["monster<br/>HP, ATK, DEF<br/>Upgrade System<br/>Epic Buffs"]
        Opponent -->|inherited by| Monster
        Monster -->|uses| EpicBuffType
    end

    subgraph BattleSys["戰鬥系統"]
        Engine["BattleEngine<br/>PlayCard<br/>EndPlayerTurn<br/>ExecuteMonster"]
        Manager["BattleManager<br/>State Machine<br/>Turn Flow<br/>Reward Generation"]
        Engine -->|manages| Player
        Engine -->|"manages (Opponent*)"| Opponent
        Engine -->|uses| Card
        Engine -->|returns| PlayResult
        Manager -->|uses| BattleState
        Manager -->|uses| Engine
        Manager -->|manages| Player
        Manager -->|manages| Monster
        Manager -->|manages| Card
    end

    subgraph UISys["UI系統"]
        UI["UI<br/>Menu Rendering<br/>Card Display<br/>Click Detection"]
        UI -->|displays| Card
        UI -->|displays| Player
        UI -->|displays| Monster
        UI -->|uses| ClassType
    end

    subgraph MainGame["主遊戲"]
        Game["Game<br/>Init, Run, Cleanup<br/>Game Loop"]
        Game -->|creates| Manager
        Game -->|uses| CardDB
        Game -->|uses| UI
        Game -->|manages| Player
        Game -->|manages| Monster
    end

    MainGame -.->|coordinates| BattleSys
    BattleSys -.->|updates| PlayerSys
    BattleSys -.->|updates| EnemySys
    UISys -.->|displays| BattleSys
    CardSys -.->|supports| BattleSys
```

## 類圖說明

### 核心系統

| 類 | 責責 |
|---|---|
| **Game** | 遊戲主控制器，初始化和運行遊戲迴圈 |
| **BattleManager** | 管理戰鬥狀態機（6 個狀態），處理回合流程 |
| **BattleEngine** | 執行卡牌播放、傷害計算、回合結束邏輯 |

### 角色系統

| 類 | 責責 |
|---|---|
| **Player** | 玩家抽象基類 |
| **warrior** | 繼承 Player，實現連擊系統、硬幣機制、特殊卡牌效果 |
| **monster** | 敵方角色，擁有等級升級和 Epic Buff 機制 |

### 卡牌系統

| 類 | 責責 |
|---|---|
| **Card** | 卡牌結構，包含 ID、名稱、標籤、效果 |
| **CardDatabase** | 靜態卡牌資料庫，提供驗證系統 |
| **CardEffect** | 40+ 卡牌效果列舉 |

### UI 系統

| 類 | 責責 |
|---|---|
| **UI** | 處理菜單、卡牌渲染、點擊檢測 |

### 狀態機制

| 列舉 | 用途 |
|---|---|
| **BattleState** | 6 狀態戰鬥流程 (玩家回合 → 怪物回合 → 獎勵選擇 → ...) |
| **ClassType** | 角色選擇 (戰士/法師/盜賊) |
| **Tag** | 卡牌標籤用於連擊要求 |
| **EpicBuffType** | 怪物 11 種 Buff 類型 |

## 主要特性

### 連擊系統 (warrior)
- Combo 計數器，到達要求值觸發組合效果
- nextReq 跟蹤下一張卡牌要求的標籤
- 各種連擊依賴效果 (COMBO_BUFF_ATK, COMBO_CHANGE 等)

### 硬幣機制 (warrior)
- 初始 2 個硬幣，每回合重置
- 卡牌可消耗硬幣以觸發效果
- COIN_TO_HP_LIMIT: 回合結束檢查剩餘硬幣決定是否增加 +5 HP 和 +5 maxHP

### 效果執行管道 (warrior)
1. **ExecuteEffect**: 出牌時立即執行
2. **ExecuteCombo**: 連擊延伸時執行
3. **EndPlayerTurn**: 回合結束時檢查延遲效果

### 怪物升級系統 (monster)
- 普通卡升級: BaseATK+1
- Epic 卡升級: BaseATK+1, GrowATK+1.0, maxHP+30
- 傳說卡升級: BaseATK+2, GrowATK+2.0, maxHP+50
- 可應用 11 種 Epic Buff

### 回合流程 (BattleManager)
1. **PLAYER_TURN**: 玩家出牌
2. **MONSTER_TURN**: 怪物攻擊
3. **REWARD_CARD_SELECT**: 選擇普通/Epic 卡
4. **REWARD_BUFF_SELECT**: 選擇 Epic Buff
5. **NEXT_LEVEL_INIT**: 初始化下一關
6. **GAME_OVER**: 遊戲結束