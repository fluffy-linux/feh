/* plugin.c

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

/* glob(3)'s GNU flags */
#define _GNU_SOURCE

#include <dlfcn.h>
#include <glob.h>

#include "feh.h"
#include "plugin.h"

/* With GLOB_PATHS (Fluffy's glibc) the pattern is a search list, {LIST}/NAME
 * a file in each of its directories, and the matches come from its index */
#ifndef GLOB_PATHS
#define GLOB_PATHS GLOB_BRACE
#endif

feh_plugin_function feh_plugin(const char *name, const char *function)
{
	feh_plugin_function result = NULL;
	char *path = getenv("FEH_PLUGIN_PATH");
	char *pattern = estrjoin("", "{", path ? path : PLUGIN_PATH, "}/", name, ".so", NULL);
	void *plugin;
	glob_t files;

	if (glob(pattern, GLOB_PATHS, NULL, &files) != 0) {
		weprintf("This needs feh's plugin %s, which is not installed", name);
	} else {
		/* It stays open: another dlopen() of it is the same plugin */
		plugin = dlopen(files.gl_pathv[0], RTLD_NOW);
		if (plugin)
			*(void **) &result = dlsym(plugin, function);
		if (!result)
			weprintf("%s", dlerror());
		globfree(&files);
	}
	free(pattern);

	return result;
}
