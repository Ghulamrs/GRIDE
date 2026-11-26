{
  "name": "cpp-sampleext",
  "groups": {
    "Sources": ["*.cpp"],
    "Headers": ["*.h"]
  },
  "build": {
    "target": "cpp-sampleext",
    "groups": ["Sources"]
  },
  "toolchain": "auto",
  "configurations": {
    "Debug|Windows": {
      "outDir": "out/Debug/Win",
      "objDir": "obj/Debug/Win",
      "defines": ["DEBUG"],
      "includeDirs": ["inc"],
      "libDirs": [],
      "libs": [],
      "optimise": "O0"
    }
  },
  "open": "Math.cpp"
}
