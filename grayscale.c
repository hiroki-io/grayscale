#include <dlfcn.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

extern bool MADisplayFilterPrefGetCategoryEnabled(int category);
extern void MADisplayFilterPrefSetCategoryEnabled(int category, bool enabled);
extern int MADisplayFilterPrefGetType(int category);
extern void MADisplayFilterPrefSetType(int category, int type);

enum { kColorCategory = 1, kGrayscaleType = 1, kUniversalAccessDMagic = 8 };

static int usage(void) {
  fprintf(stderr, "usage: grayscale [on|off|toggle|status]\n");
  return 2;
}

int main(int argc, char **argv) {
  const char *cmd = argc > 1 ? argv[1] : "toggle";
  if (argc > 2)
    return usage();

  bool filter_enabled = MADisplayFilterPrefGetCategoryEnabled(kColorCategory);
  bool current = filter_enabled &&
                 MADisplayFilterPrefGetType(kColorCategory) == kGrayscaleType;
  bool next;
  if (strcmp(cmd, "status") == 0) {
    puts(current ? "on" : "off");
    return 0;
  } else if (strcmp(cmd, "on") == 0) {
    next = true;
  } else if (strcmp(cmd, "off") == 0) {
    next = false;
  } else if (strcmp(cmd, "toggle") == 0) {
    next = !current;
  } else {
    return usage();
  }

  bool change = next != current;
  bool other_filter = filter_enabled && !current;
  // Leave another active color filter alone instead of poking the daemon.
  if (!change && other_filter)
    return 0;

  // universalaccessd only re-reads display filter prefs when poked.
  // UniversalAccess is private and not in the SDK, so it cannot be linked.
  // Resolve it before touching prefs so a failure leaves them unchanged.
  void *ua = dlopen("/System/Library/PrivateFrameworks/"
                    "UniversalAccess.framework/UniversalAccess",
                    RTLD_LAZY);
  void (*start)(int) =
      ua ? (void (*)(int))dlsym(ua, "_UniversalAccessDStart") : NULL;
  if (!start) {
    const char *err = dlerror();
    // A failed re-sync with nothing to change is not an error.
    fprintf(stderr, "grayscale: %scannot load _UniversalAccessDStart: %s\n",
            change ? "" : "warning: ", err ? err : "symbol not found");
    return change ? 1 : 0;
  }

  // When prefs already match, still poke the daemon so a screen that drifted
  // from prefs gets re-synced, unless another filter is active (see above).
  // Turning on replaces the selected filter type.
  if (change) {
    if (next)
      MADisplayFilterPrefSetType(kColorCategory, kGrayscaleType);
    MADisplayFilterPrefSetCategoryEnabled(kColorCategory, next);
  }
  start(kUniversalAccessDMagic);
  return 0;
}
