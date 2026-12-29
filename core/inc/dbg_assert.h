#ifndef CORE__INC__DGB_ASSERT_H
#define CORE__INC__DGB_ASSERT_H

#ifdef DEBUG
#define DBG_ASSERT(x) assert(x)
#else
#define DBG_ASSERT(x)
#endif

#endif // CORE__INC__DGB_ASSERT_H