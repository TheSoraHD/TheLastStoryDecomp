#ifndef ATN_RELEASEASSERT_UNK_H
#define ATN_RELEASEASSERT_UNK_H

// codegen: asserts of the debug build, empty in release. They give no code, but they count for the inlining budget of the
// compiler (docs/inlining.md): a function with enough of them makes its caller call its inline functions with bl, as the
// original does. The counts are the smallest round numbers that work; names invented.
#define RELEASE_ASSERT_UNK ((void)0)
#define RELEASE_ASSERT10_UNK \
    RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK; \
    RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK; RELEASE_ASSERT_UNK
#define RELEASE_ASSERT100_UNK \
    RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK; \
    RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK; RELEASE_ASSERT10_UNK

#endif
