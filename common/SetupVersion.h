#pragma once

// common\SetupVersion.h - the Setup this source makes: GRIDE-Setup-<GRIDE_SETUP_VERSION>.msi.
//
// Help > About (AboutBox.h) says which Setup an outlook belongs to: an installed one reads setup.txt, which Setup
// writes beside GRIDE.exe; one run from its build folder has no setup.txt and shows this number, "built for Setup
// 1.10.44" (the user, 2026-12-10: "All the About boxes should show 1.10.24 etc to monitor rapidly changing
// setups"). build-setup.ps1 stops when its -Version is not this one, so the number moves with every Setup.

#define GRIDE_SETUP_VERSION "1.10.44"
