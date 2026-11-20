{
  "name": "compilerpp",
  "groups": {
    "Sources": ["*.cpp"],
    "Headers": ["*.h"],
    "Input": ["sample.cpp"]
  },
  "build": {
    "target": "compilerpp",
    "groups": ["Sources"],
    "args": ["-run", "sample.cpp"]
  },
  "toolchain": "auto"
}
