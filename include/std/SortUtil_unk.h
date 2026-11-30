#ifndef STD_SORTUTIL_UNK_H
#define STD_SORTUTIL_UNK_H

// inferred: helpers of the inlined MSL quicksort copies (Event/Manager.cpp, atn/Loader.cpp,
// atn/RenderSystem_unk.cpp, game/CharaTask.cpp; the sorts themselves differ per file); names invented

template <class T>
inline void Swap_unk(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T>
struct Ref_unk {
    typedef T& type;
};
template <class T>
struct Ref_unk<T&> {
    typedef T& type;
};

#endif
