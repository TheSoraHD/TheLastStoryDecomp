#ifndef NW4R_SND_SOUND3DENGINE_GAME_H
#define NW4R_SND_SOUND3DENGINE_GAME_H

// nw4r::snd::Sound3DEngine and its parameters as used by the game area (atn/Sound3dEngine.cpp;
// layouts as libs/nw4r/include/nw4r/snd/snd_Sound3DEngine.h and snd_Sound3DCalculator.h)

#include "nw4r/math/VEC3.h"

namespace nw4r {
namespace snd {

class Sound3DManager;
class Sound3DListener;

// inferred: 0x28 bytes (constructor 0x80716000)
class Sound3DParam {
public:
    Sound3DParam();

    math::VEC3 position;          // 0x00
    math::VEC3 velocity;          // 0x0C
    unsigned long ctrlFlag;       // 0x18
    unsigned char decayCurve;     // 0x1C
    unsigned char decayRatio;     // 0x1D
    unsigned char dopplerFactor;  // 0x1E
    unsigned long soundUserParam; // 0x20
    void* userParam;              // 0x24
};

struct SoundAmbientParam {
    float volume;            // 0x00
    float pitch;             // 0x04
    float pan;               // 0x08
    float span;              // 0x0C
    unsigned long fxSend;    // 0x10
    float lpf;               // 0x14
    float biquadFilterValue; // 0x18
    int biquadFilterType;    // 0x1C
    int priority;            // 0x20
};

class Sound3DCalculator {
public:
    struct PanParam {
        float speakerAngleStereo;
        float frontSpeakerAngleDpl2;
        float rearSpeakerAngleDpl2;
        float initPan;
    };
    static void CalcVolumeAndPriority(const Sound3DManager& manager, const Sound3DListener& listener,
                                      const Sound3DParam& param, float* volume, int* priority);
    static void CalcPan(const Sound3DManager& manager, const Sound3DListener& listener,
                        const Sound3DParam& param, const PanParam& panParam, float* pan, float* span);
    static void CalcPitch(const Sound3DManager& manager, const Sound3DListener& listener,
                                      const Sound3DParam& param, float* pitch);
};

namespace detail {
// The weak copy of its destructor emitted here is unreferenced and stripped by the linker.
class Sound3DEngineInterface {
public:
    virtual ~Sound3DEngineInterface() {}
    virtual void UpdateAmbientParam(const Sound3DManager* manager, const Sound3DParam* param, unsigned long id,
                                    int voiceCount, SoundAmbientParam* ambientParam) = 0;
    virtual int GetAmbientPriority(const Sound3DManager* manager, const Sound3DParam* param,
                                   unsigned long id) = 0;
    virtual int GetRequiredVoiceOutCount(const Sound3DManager* manager, const Sound3DParam* param,
                                         unsigned long id) = 0;
};
} // namespace detail

class Sound3DEngine : public detail::Sound3DEngineInterface {
public:
    enum {
        UPDATE_VOLUME = 1 << 0,
        UPDATE_PAN = 1 << 1,
        UPDATE_SURROUND_PAN = 1 << 2,
        UPDATE_PRIORITY = 1 << 3,
        UPDATE_PITCH = 1 << 4
    };

    Sound3DEngine();
    virtual ~Sound3DEngine() {}
    virtual void UpdateAmbientParam(const Sound3DManager* manager, const Sound3DParam* param, unsigned long id,
                                    int voiceCount, SoundAmbientParam* ambientParam);
    virtual int GetAmbientPriority(const Sound3DManager* manager, const Sound3DParam* param, unsigned long id);
    virtual int GetRequiredVoiceOutCount(const Sound3DManager* manager, const Sound3DParam* param,
                                         unsigned long id);

protected:
    virtual void UpdateAmbientParam(const Sound3DManager* manager, const Sound3DParam* param, unsigned long id,
                                    unsigned long updateFlag, SoundAmbientParam* ambientParam);

    Sound3DCalculator::PanParam mPanParam; // 0x04
};

} // namespace snd
} // namespace nw4r

#endif
