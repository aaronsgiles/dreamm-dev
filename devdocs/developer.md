# DREAMM Developer Documentation

This page is the starting point for learning about how DREAMM works and how to extend it by creating your own .dreamm files and DREAMMPacks.



## Contents

::::: {.toc}

* [Introduction](#introduction)
    * [The DREAMM Vision](#the-dreamm-vision)
    * [DREAMM Limitations](#dreamm-limitations)
    * [Expanding Support](#expanding-support)
* [DREAMM Internals](#dreamm-internals)
    * [DREAMM’s internal filesystem](#dreamms-internal-filesystem)
    * [How game IDs are used](#how-game-ids-are-used)
    * [How DREAMM finds DREAMMPacks](#how-dreamm-finds-dreammpacks)
    * [How a game’s environment is built](#how-a-games-environment-is-built)
    * [How properties are stacked](#how-properties-are-stacked)
    * [How file scanning works](#how-file-scanning-works)
    * [How game installers are run](#how-game-installers-are-run)
    * [How raw disk access is handled](#how-raw-disk-access-is-handled)
    * [How CD audio is handled](#how-cd-audio-is-handled)
    * [How Windows system calls are handled](#how-windows-system-calls-are-handled)
* [Debugging in DREAMM](#debugging-in-dreamm)
    * [Live Information](#live-information)
    * [Logging](#logging)
    * [Interactive Debugger](#interactive-debugger)
    * [Debugging Tips](#debugging-tips)
* [Tips and Tricks](#tips-and-tricks)
    * [Miscellaneous Tips](#miscellaneous-tips)
    * [.dreamm File Conventions](#dreamm-file-conventions)
* [File Formats](#file-formats)
    * [Floppy track files](#floppy-track-files)
    * [CDDA.SOU](#cdda.sou)
* [Tutorials](#tutorials)
    * [Tutorial B1](#tutorial-b1): A PC booter game
    * [Tutorial B2](#tutorial-b2): A multi-disk PC booter game
    * [Tutorial D1](#tutorial-d1): A basic DOS game
    * [Tutorial D2](#tutorial-d2): A CD-ROM based DOS game
    * [Tutorial D3](#tutorial-d3): A DOS game with an installer
    * [Tutorial W1](#tutorial-w1): A basic Windows game
    * [Tutorial W2](#tutorial-w2): A CD-ROM based Windows game
    * [Tutorial W3](#tutorial-w3): A Windows game with an installer
* Deeper Dives
    * [.dreamm File Specification](dreammfile.html)
    * [DREAMMScript Reference](dreammscript.html)
    * [DREAMM Screen Scraping](scraping.html)

:::::



## Introduction

DREAMM was originally created as a DOS emulator for the core set of LucasArts’ SCUMM games.

Since then, it has evolved in many different directions, and as of version 4.0 can support the entire catalog of DOS, FM-Towns, and Windows games released by all the Lucas-related companies between 1980 and 2000.

After the release of DREAMM 4.0, the question was naturally: what’s next?

To figure this out, I decided it was time to articulate DREAMM’s vision.


### The DREAMM Vision

DREAMM’s goal is to bring high-quality, period-accurate emulation of DOS, Windows, and FM-Towns games to modern platforms in a user-friendly manner.

Because DREAMM’s special sauce is the user-friendly aspect of its vision, it’s worth setting more specific goals for this aspect:

* **Ease of installation**: installing a supported game should be as easy as drag & drop
    * all known official versions of games and demos across all languages should be detected and supported
    * all known official updaters should be detected and supported
    * modern re-releases from GOG, Steam, and Amazon should be detected and supported
    * game installers should either by bypassed or automated to do the right thing
* **Ease of use**: games should be playable immediately after install with little friction
    * any command-line or external configuration should be mapped to DREAMM’s user interface
    * all supported video/sound configurations should be available, even if originally selected at install time
    * manual-based copy protection should be automatically detected and solved


### DREAMM Limitations

 As I described in my old [California Extreme](https://www.youtube.com/watch?v=Mvg4ewYMsPU) talk about how not to burn out on a project, it’s also important to know what your project is *not* about.

 To this end, here are a list of self-imposed limits on what DREAMM will not support.

* **Operating systems**: only games that were designed to run on these systems will be supported
    * IBM PC Booters
    * PC/MS-DOS (any version)
    * 16-bit Windows 3.x
    * 32-bit Windows 95/98/Me or Windows NT/2000
    * FM-Towns
* **Hardware and OS requirements**: only games that meet the following criteria will be supported
    * games must support running on a single CPU
    * games must run well on Pentium 2 hardware or lower
    * Windows games must not require DirectX 8 or later
* **Official releases**: only official releases will be supported
    * cracked versions are not supported (unless they were sold by the original company)
    * later community enhancements or tweaks are explicitly out of scope (with rare exceptions)
    * no graphical enhancements (like higher resolutions or 16:9 support)


### Expanding Support

With DREAMM’s goals and non-goals now spelled out, it is time to revisit the question of what’s next after 4.0?

It seemed pretty obvious that either DREAMM could continue to support only Lucas-related games, or I could expand its scope outward to apply DREAMM’s unique user friendliness to games from other companies.
Ultimately I opted for the latter.

However, there is a ton of effort involved in creating a user-friendly experience that meets all of DREAMM’s goals:

* Tracking down all released versions of games in all languages
* Creating descriptions identifying all required files for each game
* Testing all the games and identifying any issues
* Automating the installation of games that require installers
* Writing scripts to identify and solve manual-based copy protection
* Creating icons for all the games

If DREAMM is to expand its scope, this effort would be way more than could be managed by a single person.

The solution to this is, of course, to open up DREAMM’s internal formats and structures so that outside contributors can extend DREAMM’s support to other games.

This process has involved cleaning up and formalizing a lot of DREAMM’s internals, extending support in several directions, and writing this documentation, so that the community can produce their own “DREAMMPacks” that add support for new games to DREAMM.

My hope is that the best of these packs will tick all the ease-of-use boxes described in my [vision](#the-dreamm-vision), and that many of them will be either directly bundled with DREAMM or at the very least, be easily installable with low friction in future releases.



## DREAMM Internals

In order to develop a DREAMMPack, it can be useful to understand how DREAMM operates internally.
The sections below spell out several of the more complicated processes in DREAMM so that hopefully DREAMM’s behavior will make sense.


### DREAMM’s internal filesystem

DREAMM bundles within itself (or, on macOS, within the application package), a bunch of files that contains various internals.

These files are packaged in a standard ZIP container, and can be referenced by several command-line functions using the special filename `:ifs`:

```
// list the files in the internal filesys
dreamm -dir :ifs

// extract the contents of the internal filesys
dreamm -extractall <path> :ifs
```

DREAMM always looks for these files in the `dreammifs` directory next to the application before referencing the internal ZIP container, so you can effectively override anything contained within the internal filesystem by creating a directory named `dreammifs` next to the application and laying down replacement files in the appropriate location.

Below is a description of what’s contained within each top-level directory:

* **dreammpack**: This is just the contents of DREAMM’s internal DREAMMPack, with all the Lucas-related games. If you are developing your own DREAMMPacks it might be useful to extract these and examine them to see how things work.
* **shader**: This directory contains both GLSL and HLSL versions of the shaders that DREAMM uses for rendering to the screen in OpenGL and Direct3D modes, respectively.
* **sounds**: This directory holds sound effects used during floppy emulation.
* **ui**: This directory holds fonts and images used in DREAMM’s user interface.
* **windows**: This directory holds DLL stubs and fonts referenced by Windows programs. It is mapped to `C:\WINDOWS` when running Windows programs.


### How game IDs are used

DREAMM internally uses “game IDs” to represent a specific combination of variants that describes a game.
A game ID is generally written as:

```
<descid>:<variantid>[+<addonid>...]
```

where **descid** is the object ID of the enclosing **desc** object, **variantid** is the object ID of the primary game/demo/installer/updater **variant** object, and the optional **addonid**s are the object IDs of any **addon** variants that have been applied to the game.

A colon is typically used to separate the **descid** from the **variantid**, and plus symbols are used between the **variantid** and each **addonid**.

In the installation and game delta directories, DREAMM switches the colon for a directory separator, but otherwise stores the data where you would expect:

```
<install-directory>/<descid>/<variantid>[+<addonid>...]
<delta-directory>/<descid>/<variantid>[+<addonid>...]
```

In DREAMM’s current implementation, there can be a maximum of 4 addon variants in a game ID.


### How DREAMM finds DREAMMPacks

At startup, DREAMM searches for and loads DREAMMPacks.
Here is the process explained in detail:

* Scan dreammpacks folder for dreammpacks; for each item in the directory:
    * If the item is a file with a `.dreammpack` extension, open it as a ZIP file
    * Look for a `pack.dreamm` file inside the item; if not found or invalid, move on to the next item
    * Scan the `dreamms/` directory; for each .dreamm file found:
        * Add the timestamp of the file to a running timestamp checksum
        * Load file into memory
        * Find all `$(include *)` instances, load and insert contents
        * Parse the combined result; for each **desc** object found:
            * Parse variants and other objects
            * Finalize variants; for each **variant** (game/demo/installer/upgrader/addon/fragment) object:
                * Process the **imports** property; if found, process each import in reverse order:
                    * Recursively finalize the import if it hasn’t already been
                    * For each file defined by the imported variant:
                        * If the file doesn’t exist in our list, add it to the list for this **variant**
                    * For each property defined by the imported variant:
                        * If the property isn’t already defined, import it into the properties for this **variant**
                * For each property defined by the **desc** object:
                    * If the property isn’t already defined, import it into the properties for this **variant**
                * Validate the final result
* If the running timestamp checksum doesn’t match the value at the top of the `.fastanchors.txt` file:
    * Generate a new `.fastanchors.txt` file
    * For each **variant** in each loaded .dreamm file in each loaded DREAMMPack:
        * Find the **anchorfile** property and separate the filename portion
        * Add the filename to a list, with the name of the .dreamm file
    * Write a new `.fastanchors.txt` file, containing filenames and the list of .dreamm files that use it as an anchor
* Build master list of games, using the **icon** property to group games

> **Note:** The purpose of the `.fastanchors.txt` file is to avoid loading all DREAMMPacks and .dreamm files when DREAMM is launched.
> At startup, DREAMM normally scans the executable directory to see if it contains a game to auto-launch.
> (If you specify the `-run` command it scans that directory instead.)
> This directory is quickly scanned for a match against the `.fastanchors.txt` list, and then only .dreamm files whose **anchorfile**s are present in the directory are considered.


### How a game’s environment is built

When you select a game in the Game Manager, and when you actually launch a game, DREAMM builds an “environment” for the game to run.
This environment is an assemblage of all the game’s properties, combined with user-selected options, and the creation of the game’s virtual filesystem.

Here’s a detailed look at the exact steps used to build the game’s environment:

1. Begin with the properties for the **variant**
    * Note that these have already been combined at DREAMMPack load time with those from its **import**s and from the containing **desc**
1. For each **addon** that is part of the current game:
    * Apply and override properties from the addon
1. Apply and override properties specified on the command line
1. Determine values for `ifsinstallpath`, `ifsdeltapath`, and `ifsupgradepath` variables
1. Create an empty virtual filesystem for the game
1. For each **mount** that passes its condition:
    * Create a new virtual filesystem from **srcpath**; if error, either fail or ignore based on **optional**
    * Mount the new filesystem into game’s filesystem at **vpath**
    * Apply and override properties from the **mount**
1. For each **config** that passes its condition: (done after mounts so that `file_exists()` conditions can work)
    * Determine which **option**s pass their condition
    * Find the user-selected option, or revert to highest priority default if not valid
    * Apply and override properties from the **option**
1. If the **audiohw** property contains mt32 or gmidi, synthesize an option for selecting output
1. Create the advanced options for mips and fps overrides
1. Find the user-selected values for mips and fps overrides, and apply if present
1. Resolve final **osenv**
1. Resolve final **videohw**
1. Resolve final **audiohw**
1. Select first disc (if multiple)


### How properties are stacked

Properties are an important concept in .dreamm files, and it is important to understand how they are assembled into the final set of properties that the game sees.

If you’ve read the sections above, you’ll have noted that properties are built up both at [DREAMMPack loading time](#how-dreamm-finds-dreammpacks) as well as at [environment building time](#how-a-games-environment-is-built).

This section combines the two into a single conceptual model to help understand how the final set is built.
Properties farther down the list overwrite/override any properties defined earlier:

1. Start with the properties defined in the **desc** object
1. If the base **variant** (game/demo/installer/upgrader) has an **import** property, then for each import in left-to-right order:
    * Compute the properties of that variant and apply those properties
1. Apply the properties defined in the base **variant** object
1. If the game has **addon**s, the for each addon:
    * Compute the properties of that **addon** and apply those properties
1. Apply any properties specified on the command line
1. For each **mount** that passes its condition:
    * Apply the properties from the **mount**
1. For each **config** that passes its condition:
    * Apply the properties from the selected **option**


### How file scanning works

When files or folders are dragged onto the DREAMM Game Manager window for installation, DREAMM tries its best to match then against all the games and variations described in the loaded DREAMMPacks.
This process is fairly complex and has some nuances that are important to understand if you’re struggling to get your games to detect, so here is a detailed explanation of the process.

* First, the items are sorted into three different categories: **directories**, **archives**, and **loose files**.
* Next, each item in the **directories** category is scanned individually.
* If nothing is found, then all the items in the **archives** category are scanned together as a unit.
* If nothing is found, then all the **loose files** are scanned together as a unit.
* If nothing is found, then all the **directories** are scanned together as a unit.

The term “scanned together as a unit” is important here.
When multiple items are “scanned together as a unit”, that means that they are (conceptually) put together in the same directory and scanned as if they all coexisted together.
This combining also preserves multiple files with the same name but different contents.

Next up is the actual scanning process:

* First, a complete **file list** of everything in the directory/archive is built.
    * If a known archive format is found, it is (conceptually) expanded into an `.expanded` directory next to the archive
* Then, if we haven’t yet done so, create an **expanded variant list** (EVL):
    * For each **variant** defined in each loaded .dreamm file within each loaded DREAMMPack:
        * If the **variant** is a game, demo, installer, or upgrader, add it to the EVL
        * For **game** variants, find any **addon** variants that can be applied and:
            * Create a new entry in the EVL representing that pairing of game + addon
            * Recursively find any other **addon** variants that can be applied and add them
* Next, for each entry in the **expanded variant list**:
    * If the file list for this EVL entry consists of a single file:
        * Check for a CRC match against files in the **file list**
        * If found, add the EVL to the list of matches and move on
        * If not found, and the EVL entry is an **installer** or **upgrader**, then consider it not found and move on
        * Otherwise, continue searching below
    * See if the EVL’s **anchorfile** is present in the **file list**; if not, move on
    * Scan the directory where the anchorfile was found for all the other files needed
        * Files are identified either by a name match, or by a CRC match for **exactonly** entries
    * If not all required files were found, and the variant has a non-zero **anchordepth**:
        * Scan the directory above where the anchorfile was found
        * If not found, repeat up to **anchordepth** times, moving up the directory one level each time
    * If not all required files were found at this point, move on
    * Otherwise, add the EVL entry and the directory to a list of possibilities
* For each directory where a possibility was found:
    * For each EVL possibility found in that directory:
        * Scan the directory tree for all required files, checking CRC
        * Compute the number of exact matches vs. the number of mismatches
    * Include any 100% perfect matches in the final list
    * If no 100% matches, find the EVL with the best ratio of matches to mismatches and add that to the final list


### How game installers are run

When scanning for files, if all the files for an **installer** variant are found, it is treated as an installer that can install a supported game.
In this case, DREAMM runs the installer as part of the scanning process.

Running an installer is pretty much the same as running a game: properties are accumulated, mounts are created, scripts are compiled and run, etc. just like the full game, unless they are conditionalized with `!is_installer()`.
However, there are a few key differences.

First, the installer’s files are copied to a temporary directory named `~installtemp` in the DREAMM installation directory. The `ifsinstallpath` is then set to point to that directory.

Second, a fresh new temporary directory named `~installdata` is created next to the install folder, and the `ifsdeltapath` variable is set to point to it.

Then the installer is run.
Presumably, the installer accepts configuration (ideally this is automated) and writes a bunch of files, which are redirected to the temporary `~installdata` folder.

When the installer exits, DREAMM then performs a [file scan](#how-file-scanning-works) looking for game matches.
This works just like a normal scan, except that DREAMM internally acts as if the game has an **anchordepth** set to 10, so that once an **anchorfile** is found, DREAMM scans the entire filesystem looking for files.

> **Note:** Because of the way DREAMM scans the resulting directory, if the game requires CD audio tracks or raw floppy/CD sectors, you must include the appropriate `file[]` object in both the installer and the final game. This causes DREAMM to extract the audio when setting up the installer, and then it will find the resulting `CDDA.SOU` when doing the final scan.


### How raw disk access is handled

Since DREAMM is fundamentally filesystem-based, it requires some kludges to handle games that directly access raw sectors on floppy disks or CD-ROMs.

When information queries at the drive level are received, DREAMM uses the [drivetypes](dreammfile.html#drivetypes) property to report things like drive geometry and available free space.

If the game attempts to directly read sectors from a floppy or CD-ROM drive (generally for copy protection purposes), it is handled as described below.

#### Raw Floppy Disk Access

For floppy disks, if a game attempts to read a sector directly via the floppy controller or INT 13h, DREAMM will first attempt to load a file named `<drive>:\FTRACK<TT>SIDE<S>.~RAW~`, where `<drive>` represents the drive letter of the floppy, `<TT>` represents a 2-digit track number (usually 0-39 or 0-79), and `<S>` represents the side, either 0 or 1.
If that file exists (and is [in the correct format](#floppy-track-files)), DREAMM will attempt to extract the requested sector from it and return the result.

If the above file is not found, then DREAMM searches all **mount**s that have a **vpath** pointing to the drive in question to see if one of them is a floppy disk image.
If one is found, then the track and sector are loaded from the floppy image.

If neither a file nor a disk image is found, then DREAMM will synthesize an empty floppy track, formatted with 18 512-byte sectors filled with the standard “empty” fill byte of 0xF6.

If a game attempts to directly write to a floppy sector, DREAMM will first load the track as described above, and then update the appropriate sector with new data.
It will then write the result out as a file named `<drive>:\FTRACK<TT>SIDE<S>.~RAW~`.
Typically, this will go to the delta path, keeping any changes separate from the originally installed floppy data.

#### Raw CD-ROM Access

For CD-ROMs, if the game attempts to read a sector directly via the MSCDEX driver, DREAMM will first attempt to load a file named `<drive>:\CDSECTOR<NNNNNN>.~RAW~`, where `<drive>` represents the drive letter of the CD-ROM and `<NNNNNN>` is the 6-digit LBA sector number requested.
If that file exists, DREAMM reads 2048 bytes from it and returns the data.

If the above file is not found, then DREAMM searches all **mount**s that have a **vpath** pointing to the drive in question to see if one of them is a CD-ROM image.
If one is found, then the sector is loaded from the CD-ROM image and returned.

If neither a file nor a disk image is found, then DREAMM will return an error to the read request.


### How CD audio is handled

Again, since DREAMM is filesystem-based, CD-ROM audio needs to be handled as yet another special case.
In this case, DREAMM is quite flexible in the ways it can simulate and manifest audio tracks.

> **Note:** Since games that play CD audio generally need to read the TOC (table of contents) of the CD, DREAMM is set up to synthesize a TOC based on the audio tracks available.
> The rules for synthesizing the TOC are explained at the end of this section.

#### Finding the audio

When the first audio request or TOC request comes in, DREAMM looks around for audio data in the following order:

* If a file named `<drive>:\CDDA.SOU` is found in the [appropriate format](#cdda.sou), audio comes from that.
* If a folder named `<drive>:\~OGGMUSIC` is found, it is searched for .ogg-encoded audio tracks.
* If a folder named `<drive>:\~MP3MUSIC` is found, it is searched for MP3-encoded audio tracks.
* If any **mount** that maps to *drive* is found whose **vpath** points to a CD-ROM image, the audio tracks can be read from there.
* If nothing is found, then the CD is treated as having just a single data track with no audio.

For the OGG/MP3-based options, tracks can be named pretty much anything as long as they have the track numbers embedded in the filename at the same position consistently.

#### Synthesizing the TOC

If audio comes from the CDDA.SOU file or from a CD image, the positions of the tracks are explicitly spelled out, so synthesizing a TOC is straightforward.

For the OGG/MP3-based case, DREAMM creates a fake TOC by assuming that track 2 starts at the 5 minute position, and then each subsequent track starts afterwards, with a 2 second gap between each track.

If more precision is required, you can put a `TOC.TXT` file in the same folder as the tracks.
Each line in the file contains the track starting position in `mm:ss.ff` format, plus the filename of the audio file for that track (except for track 1).
This file can be easily generated within a .dreamm file to ensure that the TOC shows up as desired.

Here is an example TOC.TXT:

```
00:02.00
05:14.35 Track-2.mp3
05:54.55 Track-3.mp3
10:02.70 Track-4.mp3
```


### How Windows system calls are handled

When a Windows binary is loaded, all referenced DLLs are also searched for and loaded at the same time (along with all *their* dependencies, etc.).
For system DLLs that DREAMM emulates, what is loaded is actually a custom stub DLL, stored in DREAMM's [internal file system](#dreamms-internal-filesystem).

These stub DLLs are designed to contain all the APIs that the equivalent system DLL has on Windows.
However, instead of containing any implementations, each API is implemented as a special call into DREAMM, using a special CPU instruction.

When that instruction is detected by DREAMM, it looks at the caller to find the name of the API that is being called, and then consults its internal list of APIs that have been implemented.
If the API is found, then DREAMM patches the stub with a different special CPU instruction representing that API implementation, so that future calls to it go directly there.

If the API is not found in DREAMM’s internal list, then an “Unimplemented API” error happens and DREAMM exits.
This is why games will load successfully, but later exit out with an error when the API is actually called.

As it turns out, many APIs referenced by games are only used in edge cases or error conditions, so waiting until the call is actually made to check for its existence enables many games to run, even if some of the more esoteric APIs are not yet implemented.



## Debugging in DREAMM

Sometimes you need to get your hands dirty and understand what a game is doing in order to get it running in DREAMM.
To help with this, there are a number of useful features and techniques that are available, described here.


### Live Information

While a game is running, you can get a lot of useful information via one of several shortcut keys built into DREAMM.
Here’s a quick rundown of what they are and what the information means.

#### Video Information: Shift+Alt+V (macOS: Shift+⌘V)

This is probably the most commonly-used information display.
It is also the most detailed.
It looks something like this:

```
                         Win32: 640×480×32 @ 59.94Hz, 11fps [1ms]
      Target: 1920×1440 (3.00×) direct3d none nosync 11fps [48ms]
          3D: tris 14(15), lines 0, draw 101%/101%, 7fps [74ms×2]
```

The top line will tell you about the current video mode: the name of the video card (CGA/VGA/etc) or Win32 in the case of Windows, followed by the configured video mode `*height*×*width*×*depth* @ *refresh-rate*Hz`.
Follwing that will be an fps number, which is the number of times the video frame information was updated in the past second. The final time in brackets is the total CPU time spent copying data from video memory into intermediate buffers.

 The second line is all about how the video is presented to you.
It shows the target resolution as `*height*×*width* (*scale-factor*×)`, followed by the type of renderer (direct3d, opengl, sdl), followed by the screen effect (none, epx, or crt), followed by the VSYNC setting (sync or nosync), followed by the number of frames that were shown in the past second. The final time in brackets is the CPU time spent building textures and sending rendering commands to your graphics card.

The third line only shows up in Windows games that are actively using Direct3D.
It shows the number of triangle primitives sent, plus, in parentheses, the final number of triangles produced after clipping, followed by the number of line primitives sent.
After that is the percentage of the screen that was covered by primitives, followed by the percentage of the screen that was covered by primitives that passed both alpha and Z buffer tests.
Next is the number of scenes that were rendered in the last second (note that some games use more than 1 scene/frame!) Finally, the time in brackets is the total CPU time spent actually rendering 3D, along with the number of threads that were used to do the drawing.


#### Audio Information: Shift+Alt+A (macOS: Shift+⌘A)

The audio summary looks something like this:

```
      Audio: 48000Hz, ahead 8× [10227us avg]
               Digital: 8-bit stereo @ 10989
                   SB16 [01______890______7]
```

The top line shows the final audio output frequency to your sound card, in Hz, along with some internal statistics about whether audio is ahead or trailing the emulation.
Subsequent lines represent active audio generators, and each displays their own information:

* Sound generators with multiple channels will typically show which channels are actively playing
* Digital sound generators will show the sample size and frequency of the source
* MIDI and MT-32 sound generators will show the name of the configured output
* CD audio generators will show the current play time and audio source


#### CPU Information: Shift+Alt+C (macOS: Shift+⌘C)

The CPU information summary will look like this:

```
             i386 [paged] 33.40 MIPS fixed
   Throttle: 71047us throttling (0 resets)
Idle skipping: 767290us idle, 8674us sleep
```

The top line of information indicates the mode the CPU is executing (either paged or flat), along with the number of instructions executed in the past second. At the end is an indication of whether the system is running in fixed or timed execution mode.

The second line shows the current throttling status.
If throttling is enabled, it will show the number microseconds spent waiting for real time to catch up to CPU time in the last second.

The third line shows the amount of time in the past second that was spent idling (i.e., spinning waiting for interrupts).
By default, DREAMM detects common VSYNC-related loops and goes into idle mode when they are seen.
The second number shows the amount of time that was explicitly spent returning time to your host OS (typically this is pretty small).


#### Memory Information: Shift+Alt+M (macOS: Shift+⌘M)

Windows applications can display the current memory situation via this shortcut.
It will show something like this:

```
           GDI Handles: 125/155
        Resource Handles: 16/16
           Misc Handles: 83/163
DESKTOP.EXE: 2 threads, 22.59MB
  ALIFE.EXE: 2 threads, 18.70MB
```

The first three lines show the current and maximum number of handles allocated for each type.
This can be used to look for handle leaks over time.

Following that is one line per active process, showing the number of live threads plus the total memory allocated by that process.


### Logging

DREAMM internally contains a lot of logging, which is grouped into various categories by name.
Each message sent to the log is categorized as either **important**, **basic**, or **verbose**.
By default, all logging is turned off in officially released builds of DREAMM.

To enable logging, use the `-log` command line option, or the `log` command in the debugger.
Both commands accept one or more comma-separated names of categories to enable/disable.
Category names can end with an asterisk to include all categories that begin with the same prefix.

Here are some examples:

```
// enable output of all important or basic messages in the dos category
dreamm -log dos

// enable output of all important, basic, or verbose messages in the dos category
dreamm -log dos+

// enable output of all important or basic messages in the dos category,
// plus all important, basic, or verbose messages in the dos.cdrom category
dreamm -log dos,dos.cdrom+

// enable output of all important, basic, or verbose messages in any category
// whose name starts with 'dos'
dreamm -log dos*+
```

> **Note:** logs can be quite verbose, so it is highly recommended that you redirect logging to a file.

Here is a list of logs currently used in DREAMM:

* **audio.adlib** — AdLib emulation
* **audio.cdda** — CD audio (CD/DA) emulation
* **audio.cms** — CMS emulation
* **audio.digital** — digital audio emulation
* **audio.midi** — MIDI emulation
* **audio.midi.gen** — MIDI output generation
* **audio.rf5c68** — RF5C68 digital audio emulation
* **audio.sb16** — SoundBlaster 16 emulation
* **audio.speaker** — PC speaker emulation
* **audio.sys** — general audio system
* **audio.tandy** — Tandy audio emulation
* **bios** — BIOS calls and behavior
* **custom** — custom CPU instructions
* **dma** — DMA controller emulation
* **dos** — DOS system calls
* **dos.async** — DOS asynchronous file I/O
* **dos.cdrom** — MSCDEX calls
* **dos.himem** — EMS or XMS calls
* **dos.memory** — DOS memory manager
* **dos.mouse** — DOS mouse handling
* **floppy** — floppy controller
* **fmtowns** — FM-Towns system calls
* **gameport** — joystick port
* **keyboard** — keyboard controller
* **lowmem** — log accesses to low memory
* **pic** — interrupt controller
* **pit** — system timer
* **ppi** — I/O ports (for keyboard and other system functions)
* **rtc** — real-time clock/CMOS
* **script** — scripting output and errors
* **serial** — serial port
* **stdout** — any text printed to stdout gets sent here
* **timers** — internal timers
* **video** — video system
* **video.bios** — video BIOS calls
* **video.crtc** — video CRT controller
* **video.dac** — palette DAC
* **video.vga.attr** — VGA attribute controller
* **video.vga.crtc** — VGA CRT controller
* **video.vga.gc** — VGA graphics controller
* **video.vga.read** — VGA frame buffer reads
* **video.vga.seq** — VGA sequencer
* **video.vga.write** — VGA frame buffer writes
* **windows** — Windows API calls
* **windows.msg** — Windows messages (in Spy++ format)
* **windows.sound** — Windows sound-related logs
* **windows.unexpected** — unexpected results from Windows that might help point to problems


### Interactive Debugger

DREAMM ships with an internal debugger that you can enable by launching with the `-debug` flag.


### Debugging Tips

* You can reference various CPU register values in debugger expressions:
    * 32-bit registers: **eip**, **eflags**, **eax**, **ebx**, **ecx**, **edx**, **esi**, **edi**, **ebp**, **esp**
    * 16-bit registers: **ip**, **flags**, **ax**, **bx**, **cx**, **dx**, **si**, **di**, **bp**, **sp**
    * 8-bit registers: **ah**, **al**, **bh**, **bl**, **ch**, **cl**, **dh**, **dl**
    * individual flags: **iflag**, **dflag**, **oflag**, **cflag**, **zflag**, **pflag**, **sflag**, **aflag**, **tflag**, **rflag**
    * linear IP: **lip** = csbase + (e)ip depending on mode
    * linear stack pointer: **lsp** = ssbase + (e)sp depending on mode
    * floating-point stack: **st0** ... **st7**
    * MMX registers: **mm0** ... **mm7**
    * segment registers: **cs**, **ds**, **es**, **fs**, **gs**, **ss**
    * segment bases: **csbase**, **dsbase**, **esbase**, **fsbase**, **gsbase**, **ssbase**
    * segment limits: **cslimit**, **dslimit**, **eslimit**, **fslimit**, **gslimit**, **sslimit**
    * descriptor tables: **gdtrbase**, **gdtrlimit**, **idtrbase**, **idtrlimit**
    * control/debug registers: **cr0** ... **cr7**, and **dr0** ... **dr7**
    * watchpoint info: **wpdata**, **wpprev**
    * exception info: **excode**
    * video position info: **vpos**, **hpos**, **frame**
    * DOS PSP base: **psp**
* Debugger expressions can also make use of a few custom functions:
    * **byte(addr)**/**word(addr)**/**dword(addr)**/**qword(addr)** — reads memory of the given size from the addr
    * **fdword(addr)**/**fqword(addr)** — reads memory of the given size from the addr and interprets it as a floating-point value
    * **set_byte(addr, val)**/**set_word(addr, val)**/**set_dword(addr, val)**/**set_qword(addr, val)** — writes a value to the given addr
    * **set_fdword(addr, val)**/**set_fqword(addr, val)** — writes a floating-point value to the given addr
    * **string(addr)**/**wstring(addr)** — reads a 0-terminated string/wide string from memory at the given addr
* The `?` command can be used to print the result of an expression to the console. (Good for testing out expressions.)
* There is limited watchpoint support. You can set a watchpoint on a range of memory via the `wp` command, but DREAMM only detects *changes* to memory, not the act of writing itself. If a value is initialized to 0 and you want to catch someone writing a 0 value to that location, you can use the `write` command to seed it with a non-zero value so that the next write produces a change that DREAMM can notice.
* Breakpoints and watchpoints can have conditions. For example, `bpint 21,ah==4c` will break on the next INT 21h call but only when AH is 4Ch. Any of the variables/functions listed above can be used in the condition.
* Breakpoints and watchpoints can also have actions. These are debugger commands that are executed upon a successful break; multiple commands can be separated by a triple ampersand. For example: `bpint 21,ah==3d,?string(ds:dx)&&&go` sets a conditional breakpoint on the DOS open file command; each time it is hit, it prints the string at ds:dx (should be the filename), and then executes a `go` command to resume execution. This example could be used to trace all file opens in a program.
* The `gc` (go conditional) command can be useful for more esoteric cases. It single steps and tests the provided condition after each instruction. For example, if you are currently in real mode and want to skip until you enter protected mode, you can do `gc (cr0 & 1)`. Or if you are in a loop and want to run until the ECX register is a certain value, you can do `gc ecx==value`.
* DREAMM can step backwards! In order to step backwards, you must first enable history tracking, which is off by default (because it’s expensive) via the `hist` command. Once enabled, you can step backwards through the history using the `sb` command (or F9) to step one instruction at a time. Note that the highlight on the instruction is now purple instead of yellow, to indicate that you are currently back in time. To return to the present time, use the `go` command (or F5).
* When stepping backwards, you can use the `sob` command to “step over” backwards to the call instruction.
* To debug a crash, use the `bpex *` command to set a breakpoint on any exception. Using this in conjunction with `hist` enables backwards stepping to help understand the events leading up to the crash.
* **(Windows)** The first things you execute will be the various DLL initialization routines. If you want to skip past those, use the `gu` command (or Shift+F11) to skip over each one until the `Mod:` field on the left side of the debugger shows your executable name, and not kernel32.dll.
* **(Windows)** If you find yourself on a thread you don’t care about, you can use the `ignore` command to ignore it when stepping.

## Tips and Tricks

Quite a lot of how to create .dreamm files is based on experience with typical game and installer behaviors.
This section attempts to capture some of the common (and less-common) situations that might lead you to a solution.


### Miscellaneous Tips

* Many CD games check for a volume label as a form of copy protection. You can simulate a volume label by creating a script that calls the <a href='dreammscript.html#drive_set_label'>drive_set_label</a> function:

```
script[setlabel]: code = drive_set_label("D", "*volumename*")
```

* If a DOS game launches but immediately quits, it might have printed something useful to the console before it exited. You can use `-log stdout` to output any console text to your system console.
* DREAMM supports an internal **test** property. You can set `test = true` in a <a href='#variant'>variant</a> or <a href='#desc'>desc</a> object and it will not be considered when showing or installing games. This is useful if something is broken and you want to fix it, but don’t want people reporting issues.
* For games that require installation, it can be helpful to install the game once on another emulator, and then see what files (and registry keys in the case of Windows) are placed on the hard disk. With that information, you can attempt to recreate the install by hand.
* Many CD games are organized with most of the files on the CD, and a subset of the files installed to the hard drive. In this case, you can often just include <a href='#file'>file</a> objects for the contents of the CD, and then add a mount for the hard drive that points to the directory where the files are copied from. For example, if the game lives at `D:\GAME\GAME.EXE` on the CD, you can add a mount like this:

```
mount[]: vpath = $(rootpath); srcpath = $(ifsinstallpath)/GAME
```

* If a Windows game is complaining about a missing CD, run the game with `-log windows`. Typically, they put up a messagebox, so you search for **MessageBox** in the log to see where the messagebox was initiated. A few steps back from that should be the location where the CD check was — from there you might get some ideas of what it was looking for.
* To pre-populate the registry for Windows games, put the contents of a standard .REG file into a variable and use a script to import it:

```
REGVER = Retail
REGISTRY = [[[$(CRLF)
    REGEDIT4
    [HKEY_LOCAL_MACHINE\Software\LucasArts Entertainment Company LLC\Monkey4\$(REGVER)]
    @="$$(rootpath)"
    "CD Path"="D:\\"
    "Executable"="$$(rootpath)\\Monkey4.exe"
    "GUID"="{12345678-9ABC-DEF0-123456789ABCDE01}"
    "Installed"=dword:00000002
    "OpenGL"=dword:00000000
]]]
script[registry]: code = winregistry_import_raw("$$(REGISTRY)")
```


### .dreamm File Conventions

These are my personal preferences and recommendations, not hard requirements.

* Use smart quotes in game titles and names. Here they are for copy/pasting: `‘ ’` instead of `'`, and `“ ”` instead of `"`.
* Remove unrelated files from game file manifests, unless they are explicitly referenced by the game, or are useful (like documentation). This includes:

```
AUTORUN.INF
SETUP.*
*.CAB
*.ICO
*.ISU
```

* In particular, for CD-based games, there is often shovelware demos and other junk on the CD that should be stripped away. (Demos should be installed as separate <a href='#variant'>demo</a> variants, of course!)
* Text files like `READ.ME`s should be listed without explicit size or crc. This helps to match more versions of the game that might differ only in the text provided.
* Don’t use Roland MT-32 as the default sound option, as it requires external ROMs to sound good. Even if it’s the preferred option with proper ROMs, it should take back seat to another option because many people don’t know how to get good results from it.



## File Formats

DREAMM reads and writes files in a couple of custom formats.
Below is documentation on these files.


#### Floppy track files

#### CDDA.SOU

