#pragma once

//Script/Var8005 emote ids. Anything >= FOLLOWER_EMOTE_FIRST is drawn by follower_emotes.c, lower values are vanilla field effects.
#define FOLLOWER_EMOTE_THINKING 0x80
#define FOLLOWER_EMOTE_HEART    0x81
#define FOLLOWER_EMOTE_SAD      0x82 //Now the 2 frame expansion animation (was a single static frame)
//Added from pokeemerald-expansion (FOLLOWER_EMOTION_*)
#define FOLLOWER_EMOTE_HAPPY    0x83
#define FOLLOWER_EMOTE_NEUTRAL  0x84
#define FOLLOWER_EMOTE_UPSET    0x85
#define FOLLOWER_EMOTE_ANGRY    0x86
#define FOLLOWER_EMOTE_PENSIVE  0x87
#define FOLLOWER_EMOTE_LOVE     0x88
#define FOLLOWER_EMOTE_SURPRISE 0x89
#define FOLLOWER_EMOTE_CURIOUS  0x8A
#define FOLLOWER_EMOTE_MUSIC    0x8B
#define FOLLOWER_EMOTE_POISONED 0x8C
#define FOLLOWER_EMOTE_FIRST    FOLLOWER_EMOTE_THINKING
#define FOLLOWER_EMOTE_COUNT    13

void CreateFollowerEmote(u8 emote);
