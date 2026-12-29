#include "game/FriendArganan.h"
#include "game/HitInfo_unk.h"
#include "math/Vec.h"

FriendArganan::FriendArganan(atn::Task* parent, int type, void* data) : PlayerTask(parent, type, data) {}

FriendArganan::~FriendArganan() {}

// inferred: Arganan takes no damage nor knockback
void FriendArganan::vf3C(HitMsg_unk* msg, int) {
    msg->m10.x *= 0.0f;
    msg->m10.y *= 0.0f;
    msg->m10.z *= 0.0f;
    msg->m90 = 0;
    msg->mResult.mDamage = 0;
}
