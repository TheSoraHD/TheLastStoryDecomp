// atn::Sound3dEngine (atn/AudioDevice.h): the 3D sound engine of the device on nw4r::snd::Sound3DEngine
#include "atn/AudioDevice.h"

namespace atn {

const Sound3dEngine::ShapeFunc Sound3dEngine::sShapeFuncs[3] = {
    &Sound3dEngine::fn_800CB09C,
    &Sound3dEngine::fn_800CB0A0,
    &Sound3dEngine::fn_800CB14C,
};

Sound3dEngine::Sound3dEngine() : mManager(0), mListener(0) {}

Sound3dEngine::~Sound3dEngine() {}

void Sound3dEngine::UpdateAmbientParam(const nw4r::snd::Sound3DManager* manager,
                                       const nw4r::snd::Sound3DParam* param, unsigned long id,
                                       unsigned long updateFlag, nw4r::snd::SoundAmbientParam* ambientParam) {
    if (updateFlag & UPDATE_VOLUME) {
        ambientParam->volume = 0.0f;
    }
    if (updateFlag & UPDATE_PRIORITY) {
        ambientParam->priority = -manager->GetMaxPriorityReduction();
    }

    const nw4r::snd::Sound3DManager::ListenerList& listenerList = manager->GetListenerList();
    if (listenerList.GetSize() != 1) {
        updateFlag &= ~(UPDATE_PAN | UPDATE_SURROUND_PAN | UPDATE_PITCH);
    }

    for (nw4r::snd::Sound3DManager::ListenerList::ConstIterator it = listenerList.GetBeginIter();
         it != listenerList.GetEndIter(); ++it) {
        const nw4r::snd::Sound3DListener& listener = *it;
        mManager = manager;
        mListener = &*it;

        if (updateFlag & (UPDATE_VOLUME | UPDATE_PRIORITY)) {
            float volume;
            int priority;
            nw4r::snd::Sound3DCalculator::CalcVolumeAndPriority(*manager, listener, *param, &volume, &priority);
            if (updateFlag & UPDATE_VOLUME) {
                const SoundShape_unk* shape = reinterpret_cast<const SoundShape_unk*>(param->soundUserParam);
                if (shape != 0) {
                    (this->*sShapeFuncs[shape->mType])(shape, mListener->mPosition, &volume);
                }
                ambientParam->volume = volume > ambientParam->volume ? volume : ambientParam->volume;
            }
            if (updateFlag & UPDATE_PRIORITY) {
                ambientParam->priority = priority > ambientParam->priority ? priority : ambientParam->priority;
            }
        }

        if (updateFlag & (UPDATE_PAN | UPDATE_SURROUND_PAN)) {
            float pan;
            float span;
            nw4r::snd::Sound3DCalculator::CalcPan(*manager, listener, *param, mPanParam, &pan, &span);
            if (updateFlag & UPDATE_PAN) {
                ambientParam->pan = pan;
            }
            if (updateFlag & UPDATE_SURROUND_PAN) {
                ambientParam->span = span;
            }
        }

        if (updateFlag & UPDATE_PITCH) {
            float pitch;
            nw4r::snd::Sound3DCalculator::CalcPitch(*manager, listener, *param, &pitch);
            ambientParam->pitch = pitch;
        }
    }
}

void Sound3dEngine::fn_800CB09C(const SoundShape_unk* shape, const Vector3& pos, float* volume) {}

void Sound3dEngine::fn_800CB0A0(const SoundShape_unk* shape, const Vector3& pos, float* volume) {
    Vector3 d = pos - shape->mCenter;
    float dist = d.Length_unk();
    if (shape->mRadius > 0.0f) {
        float t = dist / shape->mRadius;
        t = t < 1.0f ? t : 1.0f;
        *volume = 1.0f - t;
    } else {
        *volume = 1.0f;
    }
}

void Sound3dEngine::fn_800CB14C(const SoundShape_unk* shape, const Vector3& pos, float* volume) {
    Vector3 d = pos - shape->mCenter;
    float dist = d.Length_unk();
    if (shape->mRadius > 0.0f) {
        float t = dist / shape->mRadius;
        t = t < 1.0f ? t : 1.0f;
        *volume *= 1.0f - t;
    }
}

float Sound3dEngine::fn_800CB1F4(AudioDevice* engine, const SoundCore* core) {
    if (engine == 0 || core == 0) {
        return 0.0f;
    }
    float volume = 1.0f;
    if ((core->m9C & 2) == 2) {
        nw4r::snd::Sound3DManager& manager = engine->m364;
        const nw4r::snd::Sound3DListener* listener = &*manager.GetListenerList().GetBeginIter();
        nw4r::snd::SoundArchive::Sound3DParam archiveParam;
        if (engine->mArchive.detail_ReadSound3DParam(core->m98 - 1, &archiveParam)) {
            nw4r::snd::Sound3DParam param;
            param.position = core->m08.mActor.mPosition;
            param.velocity = core->m08.mActor.mVelocity;
            param.ctrlFlag = archiveParam.flags;
            param.decayCurve = archiveParam.decayCurve;
            param.decayRatio = archiveParam.decayRatio;
            param.dopplerFactor = archiveParam.dopplerFactor;
            param.soundUserParam = 0;
            param.userParam = 0;
            int priority;
            nw4r::snd::Sound3DCalculator::CalcVolumeAndPriority(manager, *listener, param, &volume, &priority);
        }
    }
    return volume * core->fn_800CA844();
}

} // namespace atn
