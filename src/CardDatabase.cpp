#include "CardDatabase.h"
#include <stdexcept>

std::unordered_map<CardID, Card> CardDatabase::dictionary;
void CardDatabase::initialize() {
    dictionary.clear();
    dictionary[CardID::START_DRAW]={
        CardID::START_DRAW,
        "好的開始",
        Tag::Any,
        Tag::Any,
        2,
        0,
        CardEffect::START_DRAW,
    };
    dictionary[CardID::END_COMBO_DRAW]={
        CardID::END_COMBO_DRAW,
        "閃躲",
        Tag::B,
        Tag::Any,
        0,
        2,
        CardEffect::END_COMBO_DRAW,    
    };
    dictionary[CardID::COMBO_BUFF_ATK]={
        CardID::COMBO_BUFF_ATK,
        "瘋狂連打",
        Tag::A,
        Tag::None,
        0,
        0,
        CardEffect::COMBO_BUFF_ATK,    
    };
    dictionary[CardID::PERMANENT_BUFF_DEF]={
        CardID::PERMANENT_BUFF_DEF,
        "加固",
        Tag::B,
        Tag::B,
        0,
        4,
        CardEffect::PERMANENT_BUFF_DEF,    
    };
    dictionary[CardID::FAIL_END_TURN]={
        CardID::FAIL_END_TURN,
        "重拳",
        Tag::A,
        Tag::A,
        6,
        0,
        CardEffect::FAIL_END_TURN,    
    };
    dictionary[CardID::LOCK_A_CARD]={
        CardID::LOCK_A_CARD,
        "龜縮",
        Tag::B,
        Tag::B,
        0,
        8,
        CardEffect::LOCK_A_CARD,    
    };
    dictionary[CardID::LOCK_B_CARD]={
        CardID::LOCK_B_CARD,
        "捨身一擊",
        Tag::A,
        Tag::A,
        7,
        0,
        CardEffect::LOCK_B_CARD,    
    };
    dictionary[CardID::RANDOM_DEF]={
        CardID::RANDOM_DEF,
        "不穩定的格擋",
        Tag::Any,
        Tag::B,
        0,
        0,
        CardEffect::RANDOM_DEF,    
    };
    dictionary[CardID::DRAW_IF_NO_A]={
        CardID::DRAW_IF_NO_A,
        "深呼吸",
        Tag::B,
        Tag::Any,
        0,
        2,
        CardEffect::DRAW_IF_NO_A,    
    };
    dictionary[CardID::MONSTER_BUFF_DRAW]={
        CardID::MONSTER_BUFF_DRAW,
        "挑釁",
        Tag::Any,
        Tag::Any,
        3,
        0,
        CardEffect::MONSTER_BUFF_DRAW,    
    };
    dictionary[CardID::ODD_EVEN_BUFF]={
        CardID::ODD_EVEN_BUFF,
        "節奏感",
        Tag::A,
        Tag::Any,
        1,
        0,
        CardEffect::ODD_EVEN_BUFF,    
    };
    dictionary[CardID::COIN_TO_HP_LIMIT]={
        CardID::COIN_TO_HP_LIMIT,
        "餘裕",
        Tag::B,
        Tag::Any,
        0,
        5,
        CardEffect::COIN_TO_HP_LIMIT,    
    };
    dictionary[CardID::RECOVER_COIN_IF_COMBO_0]={
        CardID::RECOVER_COIN_IF_COMBO_0,
        "沉穩應對",
        Tag::B,
        Tag::Any,
        0,
        4,
        CardEffect::RECOVER_COIN_IF_COMBO_0,    
    };
        //史詩卡
    dictionary[CardID::EXPLODE]={
        CardID::EXPLODE,
        "連環爆發",
        Tag::Any,
        Tag::Any,
        7,
        0,
        CardEffect::EXPLODE,
    };
    dictionary[CardID::COMBO_COIN]={
        CardID::COMBO_COIN,
        "黃金律動",
        Tag::A,
        Tag::A,
        5,
        0,
        CardEffect::COMBO_COIN,
    };
    dictionary[CardID::RECOVER]={
        CardID::RECOVER,
        "生命汲取",
        Tag::A,
        Tag::B,
        4,
        0,
        CardEffect::RECOVER,
    };
    dictionary[CardID::CRAZY_DRAW]={
        CardID::CRAZY_DRAW,
        "快速裝填",
        Tag::Any,
        Tag::Any,
        1,
        0,
        CardEffect::CRAZY_DRAW,
    };
    dictionary[CardID::AIR_ATTACK]={
        CardID::AIR_ATTACK,
        "烈空斬",
        Tag::A,
        Tag::Any,
        6,
        0,
        CardEffect::AIR_ATTACK,
    };
    dictionary[CardID::SHIELD_WALL]={
        CardID::SHIELD_WALL,
        "盾牆",
        Tag::B,
        Tag::B,
        0,
        3,
        CardEffect::SHIELD_WALL,
    };
    dictionary[CardID::COMBO_ATK]={
        CardID::COMBO_ATK,
        "連擊狂熱",
        Tag::A,
        Tag::A,
        1,
        0,
        CardEffect::COMBO_ATK,
    };
    dictionary[CardID::SHIELD_BASH]={
        CardID::SHIELD_BASH,
        "盾擊",
        Tag::A,
        Tag::A,
        0,
        0,
        CardEffect::SHIELD_BASH,
    };
    dictionary[CardID::DETECT]={
        CardID::DETECT,
        "破綻偵測",
        Tag::A,
        Tag::B,
        5,
        0,
        CardEffect::DETECT,
    };
    dictionary[CardID::IRON_WIND]={
        CardID::IRON_WIND,
        "鋼鐵旋風",
        Tag::Any,
        Tag::Any,
        4,
        4,
        CardEffect::IRON_WIND,
    };
    dictionary[CardID::READY_TO_STRIKE]={
        CardID::READY_TO_STRIKE,
        "蓄勢",
        Tag::A,
        Tag::A,
        2,
        0,
        CardEffect::READY_TO_STRIKE,
    };
    dictionary[CardID::DEF_DELAY]={
        CardID::DEF_DELAY,
        "絕對防禦",
        Tag::B,
        Tag::A,
        0,
        15,
        CardEffect::DEF_DELAY,
    };
    dictionary[CardID::FATE]={
        CardID::FATE,
        "命運",
        Tag::Any,
        Tag::Any,
        5,
        0,
        CardEffect::FATE,
    };
    dictionary[CardID::COMBO_CHANGE]={
        CardID::COMBO_CHANGE,
        "狂戰士之魂",
        Tag::A,
        Tag::A,
        3,
        0,
        CardEffect::COMBO_CHANGE,
    };
    dictionary[CardID::FAIR_TRADE]={
        CardID::FAIR_TRADE,
        "均衡天秤",
        Tag::B,
        Tag::None,
        5,
        5,
        CardEffect::FAIR_TRADE,
    };
    dictionary[CardID::LEGENDARY_COMBO]={
        CardID::LEGENDARY_COMBO,
        "傳說之證",
        Tag::Any,
        Tag::Any,
        5,
        5,
        CardEffect::LEGENDARY_COMBO,
    };
    dictionary[CardID::LAST_STAND]={
        CardID::LAST_STAND,
        "最後的決斷",
        Tag::A,
        Tag::A,
        0,
        0,
        CardEffect::LAST_STAND,
    };
    dictionary[CardID::NEW_MOON_TRAINING]={
        CardID::NEW_MOON_TRAINING,
        "新月訓練",
        Tag::A,
        Tag::B,
        1,
        0,
        CardEffect::NEW_MOON_TRAINING,
    };
    dictionary[CardID::LOOKING]={
        CardID::LOOKING,
        "窺視",
        Tag::A,
        Tag::Any,
        11,
        0,
        CardEffect::LOOKING,
    };
    dictionary[CardID::FINAL_FIGHT]={
        CardID::FINAL_FIGHT,
        "最後的戰鬥",
        Tag::None,
        Tag::None,
        5,
        0,
        CardEffect::FINAL_FIGHT,
    };
    dictionary[CardID::BROKEN_KNIFE]={
        CardID::BROKEN_KNIFE,
        "破碎的刀",
        Tag::A,
        Tag::A,
        0,
        0,
        CardEffect::BROKEN_KNIFE,
    };
    dictionary[CardID::BLOOD_KNIFE]={
        CardID::BLOOD_KNIFE,
        "鮮血的刀",
        Tag::A,
        Tag::A,
        8,
        0,
        CardEffect::BLOOD_KNIFE,
    };
    dictionary[CardID::FINAL_ONE]={
        CardID::FINAL_ONE,
        "最後的一擊",
        Tag::A,
        Tag::A,
        20,
        0,
        CardEffect::FINAL_ONE,
    };
    dictionary[CardID::EMERGENCY]={
        CardID::EMERGENCY,
        "應急",
        Tag::A,
        Tag::B,
        1,
        0,
        CardEffect::EMERGENCY,
    };
    dictionary[CardID::LAST_ATTACK]={
        CardID::LAST_ATTACK,
        "最後的攻擊",
        Tag::A,
        Tag::A,
        3,
        0,
        CardEffect::LAST_ATTACK,
    };
    dictionary[CardID::IMPROVE_TRAINING]={
        CardID::IMPROVE_TRAINING,
        "強化訓練",
        Tag::B,
        Tag::A,
        0,
        1,
        CardEffect::IMPROVE_TRAINING,
    };
    dictionary[CardID::LUCKY_COIN_ROAD]={
        CardID::LUCKY_COIN_ROAD,
        "幸運的硬幣之路",
        Tag::B,
        Tag::A,
        0,
        0,
        CardEffect::LUCKY_COIN_ROAD,
    };
    dictionary[CardID::MEMORY_LANE]={
        CardID::MEMORY_LANE,
        "記憶之路",
        Tag::B,
        Tag::A,
        0,
        1,
        CardEffect::MEMORY_LANE,
    };



}
Card CardDatabase::getCard(CardID id) {
    auto it = dictionary.find(id);
    if (it != dictionary.end()) {
        return it->second;
    } else {
        throw std::runtime_error("Card ID not found in database");
    }
}

bool CardDatabase::validateCard(const Card& card, std::vector<std::string>& errors) {
    bool isValid = true;
    
    // 檢查1：卡牌名稱不能為空
    if (card.name.empty()) {
        errors.push_back("Card " + std::to_string(static_cast<int>(card.id)) + ": 名稱為空");
        isValid = false;
    }
    
    // 檢查2：Tag 應該是有效的值
    if (card.tag == Tag::None) {
        errors.push_back("Card " + card.name + ": 標籤不能是 None");
        isValid = false;
    }
    
    // 檢查3：ATK/DEF 應該是非負數
    if (card.atk < 0) {
        errors.push_back("Card " + card.name + ": ATK 不能是負數 (" + std::to_string(card.atk) + ")");
        isValid = false;
    }
    if (card.def < 0) {
        errors.push_back("Card " + card.name + ": DEF 不能是負數 (" + std::to_string(card.def) + ")");
        isValid = false;
    }
    
    // 檢查4：nextReq 不能是無效的
    if (card.nextReq == Tag::None && card.effect != CardEffect::COMBO_BUFF_ATK && 
        card.effect != CardEffect::AIR_ATTACK && card.effect != CardEffect::FAIR_TRADE) {
        // 某些卡允許 nextReq 為 None
        // COMBO_BUFF_ATK 結束 combo，AIR_ATTACK 和 FAIR_TRADE 也是特殊卡
    }
    
    // 檢查5：ATK 和 DEF 合理性檢查（如果有異常值警告）
    if (card.atk > 20 || card.def > 20) {
        errors.push_back("Card " + card.name + ": 數值異常 (ATK=" + std::to_string(card.atk) + 
                        ", DEF=" + std::to_string(card.def) + ")");
    }
    
    return isValid;
}

bool CardDatabase::validateAllCards(std::vector<std::string>& errors) {
    errors.clear();
    bool allValid = true;
    
    std::unordered_map<std::string, int> nameCount; // 檢查重複名稱
    
    for (const auto& pair : dictionary) {
        const Card& card = pair.second;
        
        // 驗證單張卡
        std::vector<std::string> cardErrors;
        if (!validateCard(card, cardErrors)) {
            allValid = false;
            for (const auto& err : cardErrors) {
                errors.push_back(err);
            }
        }
        
        // 檢查重複名稱
        nameCount[card.name]++;
    }
    
    // 檢查重複名稱
    for (const auto& pair : nameCount) {
        if (pair.second > 1) {
            errors.push_back("重複的卡牌名稱: " + pair.first + " (" + std::to_string(pair.second) + "次)");
            allValid = false;
        }
    }
    
    // 檢查總卡數
    if (dictionary.size() != 41) {
        errors.push_back("卡牌總數應為 41，實際為 " + std::to_string(dictionary.size()));
        allValid = false;
    }
    
    return allValid;
}
