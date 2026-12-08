#ifndef GUARD_GLOBAL_BERRY_H
#define GUARD_GLOBAL_BERRY_H

#define BERRY_NAME_COUNT 7
#define BERRY_ITEM_EFFECT_COUNT 18

struct Berry
{
    const u8 name[BERRY_NAME_COUNT];
    u8 firmness;
    u16 size;
    u8 maxYield;
    u8 minYield;
    const u8 *description1;
    const u8 *description2;
    u8 stageDuration;
    u8 spicy;
    u8 dry;
    u8 sweet;
    u8 bitter;
    u8 sour;
    u8 smoothness;
};

// with no const fields

struct Berry2
{
    u8 name[BERRY_NAME_COUNT];
    u8 firmness;
    u16 size;
    u8 maxYield;
    u8 minYield;
    u8 *description1;
    u8 *description2;
    u8 stageDuration;
    u8 spicy;
    u8 dry;
    u8 sweet;
    u8 bitter;
    u8 sour;
    u8 smoothness;
};

struct EnigmaBerry
{
    struct Berry2 berry;
    u8 itemEffect[BERRY_ITEM_EFFECT_COUNT];
    u8 holdEffect;
    u8 holdEffectParam;
    u32 checksum;
};

struct BattleEnigmaBerry
{
    /*0x00*/ u8 name[BERRY_NAME_COUNT];
    /*0x07*/ u8 holdEffect;
    /*0x08*/ u8 itemEffect[BERRY_ITEM_EFFECT_COUNT];
    /*0x1A*/ u8 holdEffectParam;
};

//Berry plot save data (12 bytes). The plot key says where the plot lives: (mapGroup << 24) | (mapNum << 16) | (x << 8) | y,
//with x and y including the map offset, so a key of 0 means the slot is free. Slots fill SaveBlock2 0xB20-0xF20.
struct BerryTree
{
    u32 plot;
    u8 berry : 7;
    u8 weeds : 1;
    u8 stage : 3;
    u8 mulch : 4;
    u8 unused0 : 1;
    u16 minutesUntilNextStage : 14;
    u16 mutationA : 2;
    u8 berryYield : 5;
    u8 pests : 1;
    u8 mutationB : 2;
    u8 regrowthCount : 4;
    u8 watered : 4;
    u8 moistureLevel : 7;
    u8 unused1 : 1;
    u8 moistureClock : 7;
    u8 unused2 : 1;
};

#endif // GUARD_GLOBAL_BERRY_H
