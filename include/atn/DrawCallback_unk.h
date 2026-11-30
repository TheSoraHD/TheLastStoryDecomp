#ifndef ATN_DRAWCALLBACK_UNK_H
#define ATN_DRAWCALLBACK_UNK_H

// inferred: callbacks around the drawing of a mesh (atn::ModelBase 0x1F0; atn::ModelInstance sets them
// while it draws the shared model, atn/ModelDraw_unk.cpp calls them). Names invented.
struct DrawCallback_unk {
    void (*mFunc1)(void*, void*);
    void (*mFunc2)(void*, void*);
    void* mArg1; // inferred: atn::ModelInstance
    void* mArg2; // inferred: the model
};

// inferred: the callbacks as atn::ModelBase keeps them (0x1F0): cleared by the constructor of the model,
// set and cleared by atn::ModelInstance as a temporary that is then copied (names invented)
struct ModelCallback_unk : public DrawCallback_unk {
    ModelCallback_unk() {
        mFunc1 = 0;
        mFunc2 = 0;
        mArg1 = 0;
        mArg2 = 0;
    }
    ModelCallback_unk(void (*f1)(void*, void*), void (*f2)(void*, void*), void* arg1, void* arg2) {
        mFunc1 = f1;
        mFunc2 = f2;
        mArg1 = arg1;
        mArg2 = arg2;
    }
    // inferred: name invented
    void Clear_unk() { *this = ModelCallback_unk(); }
};

#endif
