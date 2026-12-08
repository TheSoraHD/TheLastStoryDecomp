#ifndef GMK_OPENBOARD_H
#define GMK_OPENBOARD_H

namespace atn {
class MindowsFolder;
}

#include "atn/ColliBase.h"
#include "atn/EfpHandle_unk.h"
#include "atn/Model_unk.h"
#include "game/GimmickCommon.h"

namespace gmk {

// inferred: board that opens (motion) when a character comes within "OPEN_DISTANCE". The name is
// in the DOL (__vt__Q23gmk9OpenBoard).
class OpenBoard : public GimmickCommon {
public:
    // inferred: value interpolated from a start to an end (name invented); the argument is taken by
    // reference, so it is reloaded for every member
    struct Lerp_unk {
        Lerp_unk(const float& value) : mFrom(value), mTo(value), mCur(value), mDelta(mTo - mFrom) {}
        void Set_unk(const float& value) {
            mFrom = value;
            mTo = value;
            mCur = value;
            mDelta = mTo - mFrom;
        }
        float mFrom;
        float mTo;
        float mCur;
        float mDelta;
    };

    OpenBoard(atn::Task* parent, int id, int arg);
    static GimmickCommon* fn_8042B56C(atn::Task* parent, int id, int arg); // inferred: factory
    virtual ~OpenBoard();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf1C();
    virtual void vf20();
    virtual void Start();
    virtual atn::Model* vf38();
    virtual int vf40(GimmickMsg_unk* msg);
    virtual int vf60();
    virtual void vf6C(atn::MindowsFolder* menu);
    virtual void vf70(int state);

    // inferred: interpolation of m56C over m560 frames at m564 per frame (names invented)
    void Finish_unk() {
        if (m564 >= 0.0f) {
            m56C.mCur = m56C.mTo;
            m55C = m560;
        } else {
            m56C.mCur = m56C.mFrom;
            m55C = 0.0f;
        }
        m568 = false;
    }
    void Start_unk(const float& from, const float& to) {
        m55C = 0.0f;
        m560 = 45.0f;
        m564 = 2.0f;
        m568 = true;
        m56C.mFrom = from;
        m56C.mTo = to;
        m56C.mDelta = from - from;
        if (m560 <= 0.0f) {
            Finish_unk();
        }
    }
    // inferred: the delta is computed before the value is stored (as Lerp_unk of game/Em315Coffin.h)
    void Interp_unk() {
        float t = m55C / m560;
        float d = t * (m56C.mTo - m56C.mFrom);
        float cur = m56C.mFrom + d;
        float delta = cur - m56C.mCur;
        m56C.mCur = cur;
        m56C.mDelta = delta;
    }
    void Update_unk() {
        if (!m568) {
            return;
        }
        m55C += m564;
        if (m564 >= 0.0f) {
            if (m55C < 0.0f) {
                m56C.mCur = m56C.mFrom;
                m55C = 0.0f;
            } else if (m55C < m560) {
                Interp_unk();
            } else {
                Finish_unk();
            }
        } else {
            if (m55C < 0.0f) {
                Finish_unk();
            } else if (m55C < m560) {
                Interp_unk();
            } else {
                m56C.mCur = m56C.mTo;
                m55C = m560;
            }
        }
    }

    atn::Model mModel;         // 0xF4
    atn::ColliObject mColli;  // 0x4C4
    atn::EfpFile mEfp;  // 0x54C
    float mOpenDistance;      // 0x558: "OPEN_DISTANCE"
    float m55C;
    float m560;
    float m564;
    bool m568;
    Lerp_unk m56C;
    float m57C;
};

} // namespace gmk

#endif
