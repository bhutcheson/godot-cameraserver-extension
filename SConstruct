#!/usr/bin/env python

env = SConscript("godot-cpp/SConstruct")

# Kunuleco, 2026-09-16: `backend=dummy` builds the stub sources for a platform
# that would otherwise take its native backend.
#
# Why it exists. Godot has no camera on Windows, so this extension ships in our
# client for that one platform. But a `.gdextension` that names no library for
# the platform you are running on makes Godot print six error lines on every
# single run, measured on 4.6, and a diagnostic that fires every time teaches
# people to ignore diagnostics. So a Linux library has to be there.
#
# It cannot be the real one. The Linux backend links PipeWire and xdg-desktop-
# portal, and the library then fails to LOAD anywhere those are absent:
# `libpipewire-0.3.so.0: cannot open shared object file`, measured on a clean
# ubuntu-24.04 runner and true of the WSL box this client is developed on. That
# is worse than the noise it was meant to silence, because it is a failure
# rather than a note.
#
# The stub registers both classes and enumerates nothing, which is exactly what
# is wanted on a platform whose ENGINE backend is already real and where this
# extension is never constructed.
BACKEND = ARGUMENTS.get("backend", "native")

env.Append(CPPPATH=["src/"])
sources = Glob("src/*.cpp")

library_path = "addons/CameraServerExtension/{}/libcameraserver-extension.{}{}"

if env["platform"] == "android":
    sources += Glob("src/android/*.cpp")
elif env["platform"] == "macos" or env["platform"] == "ios":
    env.Append(LINKFLAGS=["-framework", "AVFoundation"])
    env.Append(LINKFLAGS=["-framework", "CoreMedia"])
    env.Append(LINKFLAGS=["-framework", "CoreVideo"])
    env.Append(LINKFLAGS=["-framework", "Foundation"])
    env.Append(LINKFLAGS=["-framework", "Accelerate"])
    sources += Glob("src/apple/*.mm")
elif env["platform"] == "linux" and BACKEND != "dummy":
    env.ParseConfig("pkg-config glib-2.0 --cflags --libs")
    env.ParseConfig("pkg-config gio-2.0 --cflags --libs")
    env.ParseConfig("pkg-config libpipewire-0.3 --cflags --libs")
    sources += Glob("src/linux/*.cpp")
elif env["platform"] == "windows":
    env.Append(LIBS=[
        "advapi32",
        "ole32",
        "shlwapi",
        "mf",
        "mfuuid",
        "mfplat",
        "mfreadwrite"
    ])
    sources += Glob("src/windows/*.cpp")
else:
    sources += Glob("src/dummy/*.cpp")

library = env.SharedLibrary(
    library_path.format(env["arch"], env["platform"], env["SHLIBSUFFIX"]),
    source=sources,
)

env.NoCache(library)
Default(library)
