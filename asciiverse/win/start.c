/* Asciiverse, Windows only: what the start script (asciiverse/freedoom) does
 * on Unix, done before the engine starts, since Windows runs freedoom.exe
 * directly. Upstream's main() is compiled as av_engine_main
 * (asciiverse/build-windows.sh), and this main() calls it:
 *
 * - the game keeps .default.cfg and its saved games where it runs, so it
 *   runs in %APPDATA%\freedoom, never in the install folder; the engine's
 *   key settings (default.cfg beside the program) are put there on the
 *   first run;
 * - it plays Freedoom: Phase 1 (freedoom1.wad beside the program) unless
 *   -iwad names another, and "-iwad freedoom2.wad" finds Phase 2 beside the
 *   program.
 *
 * Unlike the script it does not add "-chars half -scaling 1": the
 * half-block picture is Unix only (PATCHES.md).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int av_engine_main(int argc, char **argv);

static char *join(const char *dir, const char *name)
{
	size_t n = strlen(dir) + strlen(name) + 2;
	char *p = malloc(n);

	if (!p)
		exit(1);
	snprintf(p, n, "%s\\%s", dir, name);
	return p;
}

int main(int argc, char **argv)
{
	char dir[MAX_PATH], *slash, *userdir;
	const char *appdata = getenv("APPDATA");
	char **args = calloc((size_t)argc + 3, sizeof *args);
	int n = 0, i, iwad = 0;
	DWORD len = GetModuleFileNameA(NULL, dir, sizeof dir);

	if (!args)
		return 1;
	if (len == 0 || len >= sizeof dir || !(slash = strrchr(dir, '\\')))
		strcpy(dir, ".");
	else
		*slash = 0;

	args[n++] = argv[0];
	for (i = 1; i < argc; i++)
		if (strcmp(argv[i], "-iwad") == 0)
			iwad = 1;
	if (!iwad) {
		args[n++] = "-iwad";
		args[n++] = join(dir, "freedoom1.wad");
	}
	for (i = 1; i < argc; i++) {
		char *a = argv[i];

		if (strcmp(argv[i - 1], "-iwad") == 0 && !strpbrk(a, "/\\:")) {
			char *p = join(dir, a);

			if (_access(p, 0) == 0)
				a = p;
		}
		args[n++] = a;
	}
	args[n] = NULL;

	if (appdata && *appdata) {
		userdir = join(appdata, "freedoom");
		_mkdir(userdir);
		CopyFileA(join(dir, "default.cfg"), join(userdir, ".default.cfg"),
		          TRUE);	/* only when there is none */
		_chdir(userdir);
	}
	return av_engine_main(n, args);
}
