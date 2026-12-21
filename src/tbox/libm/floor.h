/*!The Treasure Box Library
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * Copyright (C) 2009-present, TBOOX Open Source Group.
 *
 * @author      ruki
 * @file        floor.h
 * @ingroup     libm
 *
 */
#ifndef TB_LIBM_FLOOR_H
#define TB_LIBM_FLOOR_H

/* //////////////////////////////////////////////////////////////////////////////////////
 * includes
 */
#include "prefix.h"

/* //////////////////////////////////////////////////////////////////////////////////////
 * macros
 */

// Keep constant initializers valid where the compiler can select the constant expression.
#if defined(TB_COMPILER_IS_GCC) || defined(TB_COMPILER_IS_CLANG)
#   define tb_floor(x) \
    (__builtin_constant_p(x)? ((tb_int32_t)(x) - ((tb_long_double_t)(x) < (tb_int32_t)(x))) \
                            : tb_floor_impl(x))
#else
#   define tb_floor(x)              tb_floor_impl(x)
#endif

/* //////////////////////////////////////////////////////////////////////////////////////
 * interfaces
 */

/*! round down
 *
 * @param x     a finite value whose rounded result fits in tb_int32_t
 *
 * @return      the rounded integer
 */
static __tb_inline__ tb_int32_t tb_floor_impl(tb_long_double_t x)
{
    tb_int32_t integer = (tb_int32_t)x;
    return integer - (x < integer);
}

#endif
