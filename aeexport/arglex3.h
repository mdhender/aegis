//
// aegis - project change supervisor
// Copyright (C) 2014 Walter Franzini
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
// You should have received a copy of the GNU General Public License along
// with this program. If not, see <http://www.gnu.org/licenses/>.
//

#ifndef AEEXPORT_ARGLEX3_H
#define AEEXPORT_ARGLEX3_H

#include <libaegis/arglex2.h>

enum
{
    arglex_token_ref = ARGLEX2_MAX,
    ARGLEX3_MAX
};

void arglex3_init(int, char **);

// vim: set ts=8 sw=4 et :
#endif // AEEXPORT_ARGLEX3_H
