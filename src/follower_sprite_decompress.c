#include "defines.h"
#include "../include/decompress.h"
#include "../include/follower_mon_sprites.h"
#include "../include/sprite.h"

extern u8 gFollowerRequestTrampoline[];

typedef void (*RequestSpriteFrameImageCopyFunc)(u16 index, u16 tileNum, const struct SpriteFrameImage* images);

void FollowerRequestSpriteFrameImageCopyHook(u16 index, u16 tileNum, const struct SpriteFrameImage* images)
{
	u32 src = (u32) images[index].data;

	if (src >= (u32) gFollowingMonPicCompressedStart && src < (u32) gFollowingMonPicCompressedEnd)
		LZ77UnCompVram(images[index].data, (void*) (OBJ_VRAM0 + tileNum * TILE_SIZE_4BPP));
	else
		((RequestSpriteFrameImageCopyFunc) ((u32) gFollowerRequestTrampoline | 1))(index, tileNum, images);
}
