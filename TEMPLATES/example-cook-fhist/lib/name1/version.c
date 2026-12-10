/*
 * See the comment attached to the symlink_exceptions field o the project
 * config file for how the version stamp is maintained separarely for
 * each development directory and integration directory.
 */

#include <version.h>

const char *
version(void)
{
	return VERSION;
}
