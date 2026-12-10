//
// aegis - project change supervisor
// Copyright (C) 1997, 2003, 2005, 2006, 2008, 2014 Peter Miller
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 3 of the License, or (at
// your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
// General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
//

#ifndef COMMON_ABBREVIATE_H
#define COMMON_ABBREVIATE_H

/** \addtogroup abbreviate
  * \brief Abbreviate file and directory names
  * \ingroup Common
  * @{
  */
#include <common/nstring.h>

nstring abbreviate_filename(const nstring &text, size_t maxlen);
nstring abbreviate_dirname(const nstring &text, size_t maxlen);
nstring abbreviate(const nstring &text, size_t maxlen, bool keep_dot);
nstring abbreviate_8dos3(const nstring &text);

/** @} */
#endif // COMMON_ABBREVIATE_H
// vim: set ts=8 sw=4 et :
