// inferred: sound effect helpers (play a SE by name, load/release sound groups) on top of the sound
// engine lbl_8087EE90 and atn::SoundManager lbl_8087EFE8. File name invented.
#include "atn/SoundRef.h"
#include "atn/AudioDevice.h"
#include "atn/SoundCore.h"
#include "atn/SoundManager.h"
extern "C" unsigned long strlen(const char* s);




extern "C" atn::SoundRef fn_800C32E0(unsigned int id, int arg2, int arg3, float volume);

extern "C" int fn_800C3094(const char* group) {
    // inferred: the engine returns index + 1 (0 when the group does not exist)
    bool valid = lbl_8087EE90->fn_80049D74(group) - 1 != -1;
    if (valid) {
        if (lbl_8087EFE8 != 0 && lbl_8087EFE8->m34B8 != 0) {
            return lbl_8087EE90->fn_800489F4(group);
        }
    }
    return 0;
}

// inferred: returns what the engine returns (a tail call; callers test it)
extern "C" int fn_800C310C(const char* group) {
    return lbl_8087EE90->fn_80048F8C(group);
}

extern "C" int fn_800C3118(const char* group) {
    return lbl_8087EE90->fn_80049268(group);
}

extern "C" void fn_800C3124(const char* group) {
    // inferred: the engine returns index + 1 (0 when the group does not exist)
    bool valid = lbl_8087EE90->fn_80049D74(group) - 1 != -1;
    if (valid) {
        lbl_8087EE90->fn_8004937C(group);
    }
}

extern "C" void fn_800C317C() {
    lbl_8087EE90->fn_80049654();
}

extern "C" int fn_800C3184(const char* group) {
    // inferred: the engine returns index + 1 (0 when the group does not exist)
    bool valid = lbl_8087EE90->fn_80049D74(group) - 1 != -1;
    if (valid) {
        return lbl_8087EE90->fn_800496C0(group);
    }
    return 0;
}

extern "C" int fn_800C31E4() {
    return lbl_8087EE90->fn_800498A4();
}

extern "C" void fn_800C31EC() {
    lbl_8087EE90->fn_800498D4();
}

// inferred: sound system ready
inline bool IsReady_unk() {
    return lbl_8087EE90->m04 != 0 && lbl_8087EFE8 != 0;
}

// inferred: non empty name
inline bool IsValidName_unk(const char* name) {
    bool valid = false;
    if (name != 0 && strlen(name) != 0) {
        valid = true;
    }
    return valid;
}

// inferred: plays the sound effect `name` (arg3 is not used)
extern "C" atn::SoundRef fn_800C31F4(const char* name, int arg2, int arg3, float volume) {
    atn::SoundRef ref;
    if (lbl_8087EE90->m04 == 0 || lbl_8087EFE8 == 0 || !IsValidName_unk(name)) {
        return ref;
    }
    return fn_800C32E0(lbl_8087EE90->fn_80049B74(name), arg2, -1, volume);
}

// inferred: plays the sound effect `id`
extern "C" atn::SoundRef fn_800C32E0(unsigned int id, int arg2, int arg3, float volume) {
    atn::SoundRef ref;
    if (lbl_8087EE90->m04 == 0 || lbl_8087EFE8 == 0 || id == 0) {
        return ref;
    }

    atn::SoundCore* obj = lbl_8087EFE8->fn_800D0AB0(id);
    if (obj == 0) {
        return ref;
    }
    obj->mA8 = lbl_8087EFE8->fn_800CFDA0(arg3 < 0 ? 1 : arg3);
    obj->fn_800CA7D4(arg2);
    obj->fn_800C9010(id);
    obj->fn_800CA0AC(volume, 0);
    if (lbl_8087EFE8->mFx2dEnabled != 0) {
        obj->fn_800CA2FC(1.0f, 1.0f, 1.0f);
    } else {
        obj->fn_800CA2FC(0.0f, 0.0f, 0.0f);
    }
    float f = lbl_8087EE90->fn_80049E44(obj);
    if (lbl_8087EFE8->fn_800D0C1C(obj, f) == 0) {
        obj->mHandle.Stop(0);
    } else {
        lbl_8087EFE8->fn_800D19FC(obj, f);
        ref = (atn::SoundObject*)obj;
    }
    return ref;
}

// inferred: plays the 3D sound effect `name` at `pos`
extern "C" atn::SoundRef fn_800C344C(const char* name, const void* pos, int arg2, int arg3, float volume) {
    atn::SoundRef ref;
    if (lbl_8087EE90->m04 == 0 || lbl_8087EFE8 == 0 || !IsValidName_unk(name)) {
        return ref;
    }

    atn::SoundCore* obj = lbl_8087EFE8->fn_800D0AB0(lbl_8087EE90->fn_80049B74(name));
    if (obj == 0) {
        return ref;
    }
    obj->mA8 = lbl_8087EFE8->fn_800CFDA0(arg3 < 0 ? 1 : arg3);
    obj->fn_800CA7D4(arg2);
    if (lbl_8087EFE8->m3dEnabled != 0) {
        obj->fn_800C8BA4(name, (const atn::Vector3*)pos);
    } else {
        obj->fn_800C8780(name);
    }
    obj->fn_800CA0AC(volume, 0);
    obj->fn_800CA2FC(1.0f, 1.0f, 1.0f);
    if (lbl_8087EE90->fn_80049C3C(name) != 0) {
        obj->fn_800CA2FC(0.0f, 0.0f, 0.0f);
    }
    float f = lbl_8087EE90->fn_80049E44(obj);
    if (lbl_8087EFE8->fn_800D0C1C(obj, f) == 0) {
        obj->mHandle.Stop(0);
    } else {
        lbl_8087EFE8->fn_800D19FC(obj, f);
        ref = (atn::SoundObject*)obj;
    }
    return ref;
}
