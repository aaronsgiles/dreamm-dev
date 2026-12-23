# DREAMM Screen Scraping

This page is an attempt to document DREAMM’s screen scraping engine and the debugging tools available to help you use it.



## Contents

::::: {.toc}

* [Introduction](#introduction)
    * [Types of Scraping](#types-of-scraping)
    * [Scraping Regions](#scraping-regions)
* [Image Matching](#image-matching)
    * [Fingerprints](#fingerprints)
    * [Image Flags](#image-flags)
    * [Image Functions](#image-functions)
* [String Matching](#string-matching)
    * [Bitmasks](#bitmasks)
    * [Colors](#colors)
    * [Character Matching](#character-matching)
    * [String Flags](#string-flags)
    * [String Functions](#string-functions)
* [Debugging Tools](#debugging-tools)
    * [The scrape Command](#the-scrape-command)
    * [The cs Commands](#the-cs-commands)
    * [csid Regions](#csid-regions)
    * [csid Charsets](#csid-charsets)

:::::


## Introduction

Screen scraping is a technique that can be leveraged from within DREAMM’s [scripting engine](dreammscript.html) to facilitate automation of operations based on what the user sees.
It is currently used extensively for LucasArts games to offer solutions and auto-solve the manual-based copy protections present in many of the games, but could easily be extended to other operations, like auto-switching disks or automating other tasks.


### Types of Scraping

DREAMM’s scraping engine supports two different forms of scraping:

* **[Image Matching](#image-matching)** — matches pixels on the screen against one or more *fingerprints*, which are specialized hashes that break the image area into several regions and provide independent checksums for each.
* **[String Matching](#string-matching)** — extracts columns of pixels from left-to-right and matches them against a charset(dreammfile.html#charset-objects) to produce a text string which can be examined by the script.

Both types of scraping can be used at the same time, and are independent of each other, although they do share some common concepts like [regions](#scraping-regions).

Image Matching is obviously most useful for situations that don’t involve text, but becomes more involved when having to deal with multiple different video modes that games may support.

String Matching is best employed in situations where there are text-based instructions that need to be parsed; however, supporting games that ship in multiple languages creates additional challenges.


### Scraping Regions

Both Image Matching and String Matching rely on **regions**, which are simply lists of rectangular areas of interest.
These lists are assembled together and encoded into a **region string**, which is then passed to the various script functions that do the matching.

An important thing to understand about regions is that they are **resolution independent**, meaning that the coordinates are stored as fractions (currently 12-bit fixed point) and multiplied by the current resolution.
This means that the same region can often be used for games that run at multiple resolutions.

Regions are encoded in a base64-like string format both for compactness and to ensure that translation between fractional and screen coordinates is handled consistently.
DREAMM uses the string as a hash to create a cache of regions that help optimize its computations.

If you really need to create a region dynamically, you can use the [scraper_region](dreammscript.html#scraper_region) function to build up a region programmatically, using coordinates relative to the current video mode.
You can also use [scraper_rects](dreammscript.html#scraper_rects) to get a list of the rectangles in a region, mapped to the current video dimensions.


## Image Matching

Image Matching is a scraping tool that computes a **fingerprint** for the pixels described by a given [region](#scraping-regions).
This fingerprint can then be compared against one or more known fingerprints to produce a match.

When performing image matching, if you provide a region that has multiple overlapping rectangles, the rectangles will cancel each other out in areas that overlap (technically, they are exclusive-or’ed together).
This allows you to define a large region and then easily carve out areas to ignore by just adding new rectangles on top of the outer region.


### Fingerprints

The fingerprint computation is not just a simple checksum over the pixels.
Rather, the image region is split into a 3×3 grid of tiles, and each tile is checksummed independently.
In addition, the fingerprint also contains an encoding of the center pixel within each tile, which can be used as a quick negative check to save having to compute the full checksum.

The reason for the 3×3 grid is to help in situations where there is a user-controlled mouse pointer which may disrupt the checksum calculation.
In this situation, the pointer may overlap up to 4 of the tiles (imagine the case where the pointer is right on an inner corner between tiles), and so a match might still be considered valid with as few as 5 matching tiles.
Obviously this mitigation only works if the size of the overall region is at least 3× the size of the mouse pointer.


### Image Flags

When doing image matching, you can specify a few flags to control its operation:

* **MF_COLLAPSE16** — this flag “collapses” 8-bit pixel values down to 4 bits, by ORing the top and bottom nibbles together. This flag is admittedly fairly specialized for some of the LucasArts 16-color adventure games, which use a custom palette in 256-color mode that allows them to write the color value to either nibble. Combining the upper and lower nibbles in this case produces identical fingerprints to normal 16-color modes.
* **MF_MOUSE** — this flag indicates that a mouse pointer may be present, and requires only 5 of the 9 tiles to match in order to be considered a valid fingerprint match. Without the flag, all 9 tiles must match to be considered valid.

These flags may be used together if desired.


### Image Functions

There are two scripting functions related to image matching:

* [scraper_match](dreammscript.html#scraper_match) lets you specify a region and a list of one or more comma-separated fingerprints to match against. Each fingerprint can have an associated string, which is returned if it is the best match (and meets the minimum requirements for a match, either 5 or 9 tiles).
* [scraper_fingerprint](dreammscript.html#scraper_fingerprint) lets you compute the current fingerprint value for the specified region.
 This is useful in scripts if you have a region already picked out and want to output the fingerprint when you encounter an image you don’t recognize.

Both of these functions support the **MF_\*** flags above.


## String Matching

The second form of scraping is string matching.
When doing a string match, you specify a [region](#scraping-regions), a [charset](dreammfile.html#charset-objects), and a color, and DREAMM attempts to use that information to read the pixels on the screen and construct a string of text.


### Bitmasks

Regions behave a bit differently than in [Image Matching](#image-matching) in that each rectangle describes an independent line of text.
Overlapping regions don’t cancel either out; rather, each rectangle is processed in order.
Only the top, left, and right sides of each rectangle matter in this case; the height is implicitly defined by the charset.

DREAMM begins string scraping by creating a list of columns.
Each column is the height of the charset, and is stored as a bitmask, where a 1 means the pixel matches the specified color, and 0 means it doesn’t.
DREAMM works from left to right within each rectangle, taking each column of pixels and creating a bitmask for it.
Once a rectangle is fully scanned, an empty bitmask is inserted into the list, and then the next rectangle is processed, adding to the same list.


### Colors

The way that color is processed is dependent upon the current video mode.
In video modes with 256 or fewer colors, DREAMM will use the palette index as the color to match against.
In addition, you can specify up to 8 different colors to match against by specifying them in a tuple.
For example, to match against any of color 0, 2, or 74, you can specify a color of `[ 0, 2, 74 ]`.

In video modes with more than 256 colors, you specify the RGB values directly, and only one color is supported.
So to match against #FF7788 you would pass 0xff7788 as the color.


### Character Matching

When the full list of bitmasks is complete, DREAMM then begins identifying characters.

First, it skips over any blank columns.
Then it walks through the characters defined in the charset looking for matches against the current set of bitmasks.
Of all the matches found, DREAMM selects the longest one and adds that character to the string before proceeding.

If the current pattern does not match any characters, DREAMM ignores the mystery character and skips ahead to the next blank column.
(Or you can instruct DREAMM to insert a placeholder character instead; see the [String Flags](#string-flags) section below.)

> **Note:** Because DREAMM skips over blank columns, the final string will contain no spaces.


### String Flags

When doing string matching, you can specify a few flags to control its operation:

* **SF_HALFWIDTH** — this flag only makes sense for video modes with 16 colors or less. What it does is work in pairs of columns rather than a single column. For each pair of columns, the pixel values are combined by taking the first column’s pixel value, shifting it up by the pixel depth (1, 2, or 4) and adding it to the second column’s pixel value. The purpose of this flag is to allow matching for games that generate dithered high-resolution graphics where the text may not be a solid color due to the dithering.
* **SF_BGCOLOR** — this flag indicates that the color specified is a background color rather than the color of the text. This effectively inverts the bitmask before comparing, and can be useful in circumstances where text is drawn against a solid color background.
* **SF_PLACEHOLDERS** — this flag indicates that a placeholder character (ASCII 1) should be inserted into the string whenever an unexpected character is encountered. Normally DREAMM just skips over anything it doesn’t recognize. This can be useful for debugging or making sure that your character set is complete.

These flags may be used together if desired.


### String Functions

At the moment there is just a single function for string matching:

* [scraper_string](dreammscript.html#scraper_string) lets you specify a region, a charset, and a color to extract, along with 0 or more of the flags above. It simply returns the string that it found.


## Debugging Tools

DREAMM’s debugger offers some powerful tools for defining scraping regions, creating fingerprints, and generating charsets.
To enable the debugger, run DREAMM with the `-debug` flag.

When broken into the debugger, you can type the `g` command, or press the `F5` key, to resume execution.

While in the debugger you can also press the `F4` to view the current screen without resuming execution.
Any key or mouse click will return you to back to the debugger proper.

While the game is running, press the `Right Shift` key to break back into the debugger.


### The scrape Command

To define an image matching region and generate a fingerprint, break into the debugger when the image you want is on screen.

Once you’re at the debugger prompt, use the **scrape** command to begin creating a region.
If you already have a region and want to modify it, include the encoded region string as a parameter to the scrape command.

**scrape** will show you the game screen, and your cursor should be a crosshair.
Click and drag a rectangle around the region you want to include in the fingerprint; areas outside of this region will be drawn dimmed.

> **Note:** The border of each rectangle is drawn *outside* of the actual area, so be aware that the border pixel is not included in your region.

To add rectangles to the region, hold down the `Shift` key and click to drag a second rectangle.
Note how the rectangles interact with each other; a pixel is only included if it is contained within an odd number of rectangles.
This allows you to define an overall region to include and carve out exceptions by adding rectangles within the first.

If you want to remove a rectangle you have drawn, right click on it.

Once you’re happy with how the region looks, press `Return` or `Esc` to get back to the debugger, which will show you both the region string as well as the fingerprint for what’s currently there.

In addition to navigating with the mouse, some keyboard shortcuts/commands are also available:

|Keys|Behavior|
|--|------------------------|
|`←` `→` `↑` `↓`|Moves the highlighted rectangle by one pixel in the given direction.|
|`Shift ←` `Shift →`|Increases or decreases the width of the highlighted rectangle.|
|`Shift ↑` `Shift ↓`|Increases or decreases the height of the highlighted rectangle.|
|`Backspace` `Delete`|**Delete**. Removes the currently highlighted rectangle from the list.|
|`D`|**Duplicate**. Makes a copy of the currently highlighted rectangle. The new rectangle is offset by 4 pixels in both directions and becomes the highlighted rectangle.|
|`A`|**All**. Replaces the current region with a single rectangle covering the entire screen.|
|`H`|**Horizontal Mirror**. Mirrors the left half of the region into the right half.|
|`V`|**Vertical Mirror**. Mirrors the top half of the region into the bottom half.|
|`N`|**Toggle Info**. Enables or disables the display of rectangle coordinates (in the top-left corner) and size (in the bottom-right corner).|

 For non-destructive commands that operate on the highlighted rectangle, if no rectangle is currently highlighted, the topmost rectangle is implied and becomes highlighted.
 As long as you don’t move the mouse, the highlight will stick with the current rectangle, even if it moves out from under the crosshair.
 Once you move the mouse, all bets are off and the highlighted rectangle tracks with the mouse.


### The cs Commands

For string matching, DREAMM’s debugger features a number of commands related to managing charsets.
All charset-related commands begin with a 'cs' prefix:

|Command|Description|
|--|-------------------------|
|`cslist`|Lists the available charsets.|
|`cssel <name>`|Selects a charset to work with.|
|`csload <filename>`|Loads the charset defined in the given file.|
|`cssave <filename>`|Saves the current charset to the given file.|
|`csid`|Identify characters using the selected charset.|

To begin working with the cs functions, you must first select a charset via the **cssel** command.
This charset can be one that already exists in the current game’s .dreamm file, or one that you loaded via the **csload** command, or one of the [built-in charsets](dreammscript.html#scraper_string).
To create a new charset, just specify a non-existent name to **cssel** and a blank charset will be created.

Once you have a charset selected, use the **csid** command to switch to the game screen and begin working.
**csid** is a multi-purpose tool that lets you define string matching regions, determine character colors, and modify charsets.
If you already have a region you want to work with or modify, pass the encoded region string as a parameter to the **csid** command.


### csid Regions

Much like the [scrape](#the-scrape-command) command, you can use the **csid** command to define a region for string matching.
The interface is very similar, albeit with some extra features needed for charsets and strings.

Click and drag a rectangle around the region you want to include in the identification; areas outside of this region will be drawn dimmed.
The height of the rectangle you draw is fixed to the charset height, which defaults to 8 pixels.
If you need to change the height of the charset, use the `Shift ↑` and `Shift ↓` keyboard commands.

> **Note:** The border of each rectangle is drawn *outside* of the actual area, so be aware that the border pixel is not included in your region.

To add rectangles to the region, hold down the shift key and click to drag a second rectangle.
Unlike with the **scrape** command, each rectangle represents an individual line of text.

If you want to remove a rectangle you have drawn, right click on it.

In the bottom-left corner you will see an indication of the current charset height and color, along with any flags that are active.
Below that will be the current scraping results; once you have everything aligned and set up properly this should be the string you want.
Any unrecognized characters will show up as a smiley face.

Once you’re happy with how the region looks, press `Return` or `Esc` to get back to the debugger, which will show you both the region string as well as the string that was identified.

In addition to navigating with the mouse, some keyboard shortcuts/commands are also available:

|Keys|Behavior|
|--|-------------------|
|`←` `→` `↑` `↓`|Moves the highlighted rectangle by one pixel in the given direction.|
|`Shift ←` `Shift →`|Increases or decreases the width of the highlighted rectangle.|
|`Shift ↑` `Shift ↓`|Increases or decreases the height of the charset (affects all rectangles).|
|`Backspace` `Delete`|**Delete**. Removes the currently highlighted rectangle from the list.|
|`D`|**Duplicate**. Makes a copy of the currently highlighted rectangle. The new rectangle is offset to just below the current rectangle.|
|`C`|**Toggle Color**. Cycles to the next color represented in the selected region. Colors that don’t match the specified color are dimmed, so you can use this as a way to figure out the text color.|
|`1-8`|**Select Color Slot**. Switches between one of 8 color slots to be targeted by Toggle Color. In 256-color and lower modes, you can have up to 8 different colors to match against, while in true-color modes you can have 2 colors.|
|`Shift C`|**Toggle Secondary Color**. Cycles to the next secondary color represented in the selected region.|
|`H`|**Toggle Half-Width**. Switches between normal and half-width mode.|
|`B`|**Toggle Background**. Switches between foreground and background color matching mode.|
|`E`|**Edit Charset**. Enables editing of the matched string. See the [csid Charsets](#csid-charsets) section for more details.|
|`N`|**Toggle Info**. Enables or disables the display of rectangle coordinates (in the top-left corner) and size (in the bottom-right corner).|

For non-destructive commands that operate on the highlighted rectangle, if no rectangle is currently highlighted, the topmost rectangle is implied and becomes highlighted.
As long as you don’t move the mouse, the highlight will stick with the current rectangle, even if it moves out from under the crosshair.
Once you move the mouse, all bets are off and the highlighted rectangle tracks with the mouse.


### csid Charsets

In addition to defining regions, the **csid** command also allows you to identify bit patterns as characters, creating charsets that can be included in your .dreamm files.

If you’re creating a new character set, pick a unique name and execute `cssel <name>`.
This creates a blank character set with a height of 8 pixels that you can add new characters to.

If you want to modify a character set that’s already in a .dreamm file, use the **cslist** command to get a list of character sets by name, and then execute `cssel <name>` on it to select it.

If you have a charset already saved to disk, then you can load it by running `csload <filename>`.
Loading a character set implicitly selects the set that you loaded, so no need for a **cssel** command here.

Once loaded, use the **csid** command on a screen where text appears, and position the rect over a line of text.
If your character set is larger/smaller than 8 pixels, adjust the height via `Shift ↑`/`Shift ↓`.
Use the `C` key to cycle through colors until the text is highlighted.

At this point, the bottom-left of the screen will show the scraped string, with smiley face characters inserted wherever an unknown character pattern is seen.
Use the `E` key to enter edit mode.
A cursor will appear on the string line at the bottom, and only one of the characters will remain highlighted on the screen.

Use the arrow keys to navigate between characters, and type any missing/incorrect characters to assign the highlighted bit pattern to that character.
When finished, press `Enter` or `Esc` to exit.

DREAMM assumes that characters are separated by blank columns, but if that’s not the case, you can use `Shift ←` and `Shift →` to adjust the width of the highlighted character before typing it to commit the bits to the charset.

Save your work using `cssave <filename>`.
If you loaded your character set via **csload**, or if you’ve previously saved, you don’t need to re-specify the filename; **cssave** will use the last filename.
