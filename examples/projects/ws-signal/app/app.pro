{
  "name": "app",
  "kind": "program",
  "groups": { "Sources": ["*.cpp"] },
  "references": ["../filters/filters.pro", "../report/report.pro"],
  "prebuilt": [
    { "name": "scale", "include": ["../prebuilt/scale/include"],
      "libraries": { "x86_64-windows": ["../prebuilt/scale/lib/Win/scale.lib"], "tms6747": ["../prebuilt/scale/lib/C6747/scale.lib"] } }
  ]
}
