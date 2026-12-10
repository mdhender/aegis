/*
 *      fhist - file history and comparison tools
 *      Copyright (C) 2002, 2008, 2010 Peter Miller
 *
 *      This program is free software; you can redistribute it and/or modify
 *      it under the terms of the GNU General Public License as published by
 *      the Free Software Foundation; either version 3 of the License, or
 *      (at your option) any later version.
 *
 *      This program is distributed in the hope that it will be useful,
 *      but WITHOUT ANY WARRANTY; without even the implied warranty of
 *      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *      GNU General Public License for more details.
 *
 *      You should have received a copy of the GNU General Public License
 *      along with this program. If not, see
 *      <http://www.gnu.org/licenses/>.
 */

#ifndef COMMON_QUIT_H
#define COMMON_QUIT_H

#include <common/main.h>

/**
  * The quit function is used to exit the program.  It shall be used in
  * preference to the exit() function, because this allows cleanup
  * actions to take place.
  */
void quit(int) ATTR_NORETURN;

#endif /* COMMON_QUIT_H */
