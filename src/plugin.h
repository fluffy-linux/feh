/* plugin.h

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to
deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
sell copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies of the Software and its documentation and acknowledgment shall be
given in the documentation and software packages that this Software was
used.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

*/

#ifndef PLUGIN_H
#define PLUGIN_H

#include <stdio.h>

/*
 * What needs a library, or a program, that the rest of feh does without is in
 * a plugin: NAME.so, in a directory of PLUGIN_PATH.  A plugin uses feh's own
 * functions and variables as any of its files does.
 *
 * FEH_PLUGIN(NAME, FUNCTION) is a pointer to FUNCTION of the plugin NAME, or
 * NULL after a warning, when there is no such plugin.
 */
#define FEH_PLUGIN(name, function) \
	((__typeof__(&function)) feh_plugin(name, #function))

typedef void (*feh_plugin_function)(void);

feh_plugin_function feh_plugin(const char *name, const char *function);

/* curl.so */
char *feh_http_load_image(char *url);

/* shell.so */
int feh_shell_run(const char *command);
FILE *feh_shell_open(const char *command);

/* png.so: feh_png.h */

#endif				/* PLUGIN_H */
