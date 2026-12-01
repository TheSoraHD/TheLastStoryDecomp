#ifndef ATN_COPY_UNK_H
#define ATN_COPY_UNK_H

namespace atn {

// inferred: returns a copy of its argument (name invented). Reading a pointer or a value through this
// inline makes a temporary that changes the evaluation order and the register numbering the way the
// original does where no named accessor does it (approved by the user 2026-12-01, decisiones-20261201).
// Use it only where a named accessor (PosOf_unk, StateOf_unk...) does not give the original code, with
// an `// inferred:` comment at each use.
template <class T>
inline T Copy_unk(const T& v) {
    return v;
}

} // namespace atn

#endif
