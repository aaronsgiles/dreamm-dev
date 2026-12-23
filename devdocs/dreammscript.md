# dreammscript documentation

This page describes DREAMM’s internal scripting language.
It is a work in progress.



## Contents

::::: {.toc}

* [Language description](#language-description)
   * [Language basics](#language-basics)
   * [Custom objects](#custom-objects)
* [Scripting environments](#scripting-environments)
   * [Condition environment](#condition-environment)
   * [Pre-launch environment](#pre-launch-environment)
   * [In-game environment](#in-game-environment)
   * [Notifications](#notifications)
* [Function descriptions](#function-descriptions)
   * [General-purpose functions](#general-purpose-functions)
   * [Environment functions](#environment-functions)
   * [Disk and mount functions](#disk-and-mount-functions)
   * [File functions](#file-functions)
   * [Blob functions](#blob-functions)
   * [Notification functions](#notification-functions)
   * [System functions](#system-functions)
   * [Overlay functions](#overlay-functions)
   * [Keyboard functions](#keyboard-functions)
   * [DOS mouse functions](#dos-mouse-functions)
   * [Misc input functions](#misc-input-functions)
   * [Screen scraping functions](#screen-scraping-functions)
   * [Video functions](#video-functions)
   * [Floppy functions](#floppy-functions)
   * [CPU functions](#cpu-functions)
   * [CD-DA functions](#cd-da-functions)
   * [DOS functions](#dos-functions)
   * [Windows functions](#windows-functions)

:::::



## Language description

DREAMM’s scripting language is a C-like language that is used internally in several places within DREAMM.
This page describes where it is used, its syntax, and the list of built-in functions.


### Language basics

DREAMMScript is fundamentally a C-like language, but tailored for a scripting environment.

* **Operators:** The standard set of C operators and operator precedence is supported, including ternary ?: and short-circuiting logical and/or.
* **Control flow:** DREAMMScript supports standard C syntax **if**, **for**, and **while** statements (but not **do...while**).
* **Variable declarations:** Variables are not explicitly declared. Rather, to declare a variable, just begin using it.
* **Variable types:** Variables are not explicitly typed. The type of a variable is inferred from its usage. Internally, DREAMMScript treats variables as either integers, floating-point, or strings. A couple of special [custom objects](#custom-objects) are also used by some built-in functions.
* **Tuples:** DREAMMScript does not have formal array or structure types, but it does have tuples, which are arbitrary lists of other variables. Tuples are created and accessed similar to C arrays via square brackets.
* **Variable scope:** All variables in DREAMMScript are global to a given script, even those used in functions. This means that functions should use uniquely-named variables. It also means that recursion isn’t really possible.
* **Code flow:** DREAMMScript code doesn’t have a `main` function. Rather, execution of statements flows through the code (similar to JavaScript).
* **Functions:** Functions can be defined via the `func` keyword. Functions can have parameters, which are treated like local variables.

Here is an example script showing some of the behaviors described above:

```
// this is executed first; echo is a built-in function
echo("Hello");

// defines a function taking one parameter
func myfunc(value)
{
    // this appends value to 'totalstring', which is initialized elsewhere
    totalstring += value;

    // return a value from the function
    // since 'value' is implicitly typed, the result of value + 1 depends on the type
    return value + 1;
}

// this implicitly declares a variable named 'totalstring' with a string type
totalstring = "";

// define a tuple containing three items
tuple = [ 45.24, "hello", 23 ];

// call our function
// after this call 'totalstring' will be "23" and 'result' will be 24
result = myfunc(tuple[2]);

// call our function again
// after this call 'totalstring' will be "23Skidoo" and 'result' will be "Skidoo1"
result = myfunc("Skidoo");
```

### Custom objects

DREAMMScript has support for custom objects.
Currently there are two custom objects defined:


#### file objects

**file** objects represent a handle to an open file.
They are created by [file_open](#file_open) or [file_create](#file_create) functions.
Remember that since all variables are global, files opened this way remain open until explicitly closed via [file_close](#file_close).

* To check whether a file is valid, convert it to an integer type or use it in a boolean expression. True/non-zero means valid.
* To get the path of the file, convert it to a string type, or use it in a string expression.

```
// open a file
file = file_open("README.TXT");

// is it valid?
if (file)
echo("File path is: " + str(file));

// close the file
file_close(file)
```

#### blob objects

**blob** objects represent an arbitrary block of binary data, with an optional mask.
Blobs are created by [blob_create](#blob_create) and are used in a number of [file](#File-functions) and [CPU](#CPU-functions) functions as parameters.

* To get the size of a blob, convert it to an integer type or use it in an integer expression.
* To get a string representation of the blob, convert it to a string type, or use it in a string expression.

```
// create a blob
blob = blob_create("String", 0);

// return the size (7 in this case)
size = int(blob);

// output the blob contents (careful -- may generate a HUGE string!)
echo("Blob = ", str(blob));

// delete the blob by overwriting any variables holding it
blob = 0;
```



## Scripting environments

The core scripting language is used in three distinct environments, all described within a [.dreamm](dreammfile.html) file:

* [Condition environment](#condition-environment): within a `condition` statement
* [Pre-launch environment](#pre-launch-environment): before a game is launched
* [In-game environment](#in-game-environment): while a game is running

Because these environments are quite distinct from each other, they each have their own sets of available functions.
See descriptions below for a list of what is supported in each.


### Condition environment

The **condition environment** is the most unique among these three environments.
Conditions are used in .dreamm files for many objects, and are simple expressions that must ultimately return a Boolean true/false value.

Conditions do not support functions or control flow (if/while/for).

Conditions are evaluated when creating the environment for a game, which is done both in the frontend when a game variant is selected, and also when the game or an installer/upgrader is launched.

Below are some real-world examples of condition expressions:

```
condition = $(JOYSTICK_WARNING)
condition = is_installer() || is_upgrader()
condition = file_exists("$$(rootpath)\\SETUP.EXE")
```

> **IMPORTANT:** Because scripts are defined in .dreamm files, all dreamm file variable substitution is handled prior to the script being processed.
> See the [.dreamm File Specification](dreammfile.html#substitution) for details on how variable substitution is handled.

Condition environment expressions have access to the core scripting language, plus these functions:

* [General-purpose functions](#general-purpose-functions)
* [Environment functions](#environment-functions)


### Pre-launch environment

The **pre-launch environment** is available when a script is run outside of the context of a running game.
At the moment this is used exclusively for custom configuration options, where a script can be directly embedded via the `script` property.

Pre-launch scripts are executed in the frontend when a game variant is selected; when the particular configuration option is selected; and just before the game is launched.

Here is a minimal example to show the environment:

```
config[pilot]:
   title = Pilot
   condition = is_game() || is_demo()
   script = [[[$(CRLF)
   func populate()
   {
      options = "option[-create]: name = New Pilot...\n";
      if (!game_running())
            options += "option[-delete]: name = Delete Pilot...\n";
      return options;
   }
   ]]]
end
```

Pre-launch environment scripts have access to the full scripting language, plus these functions:

* [General-purpose functions](#general-purpose-functions)
* [Environment functions](#environment-functions)
* [Disk and mount functions](#disk-and-mount-functions)
* [File functions](#file-functions)
* [Blob functions](#blob-functions)


### In-game environment

The **in-game environment** is used when executing a script while a game is actually loaded and running.
This environment provides the richest set of functions, allowing for quite a bit of manipulation.

In-game scripts are executed when the game is launched.
At this time, they may register for [notifications](#notifications) to act on particular events.

In-game environment scripts are defined as standalone script objects in .dreamm files:

```
script[modesel]:
condition = is_demo()
code = [[[$(CRLF)
input_lockout(true);
wait("int21", 0x0b); keyboard_type("$(VIDEOMODE)");
input_lockout(false);
]]]
end
```

In-game environment scripts have access to the full language, plus these functions:

* [General-purpose functions](#general-purpose-functions)
* [Environment functions](#environment-functions)
* [Disk and mount functions](#disk-and-mount-functions)
* [File functions](#file-functions)
* [Blob functions](#blob-functions)
* [Notification functions](#notification-functions)
* [System functions](#system-functions)
* [Overlay functions](#overlay-functions)
* [Keyboard functions](#keyboard-functions)
* [DOS mouse functions](#dos-mouse-functions)
* [Misc input functions](#misc-input-functions)
* [Screen scraping functions](#screen-scraping-functions)
* [Video functions](#video-functions)
* [Floppy functions](#floppy-functions)
* [CPU functions](#cpu-functions)
* [CD-DA functions](#cd-da-functions)
* [DOS functions](#dos-functions)
* [Windows functions](#windows-functions)


### Notifications

In the in-game environment, the system will ping the scripting engine with notifications when various events occur.
Each notification has a name and an optional parameter.
A few notifications allow callbacks to return a response.

These events can be detected and acted on in several ways:

* Using the [wait](#wait) function, which blocks execution until the event occurs.
* Using the [hook](#hook) function to register a script function that will be called when the event occurs.
* Defining a script function with the same name as the notification, and it will be implicitly registered as if [hook](#hook) had be called.

> **IMPORTANT:** Functions registered with [hook](#hook) (either explicitly or implicitly) are expected to complete quickly, and thus cannot call blocking functions.
> If you wish to call a blocking function from one of these handlers, use [script_run_async](#script_run_async) to call another function asynchronously, and have that function make the blocking calls.

The following notifications are currently defined for all OS environments:

|Notification|Description|
|--|--------------------|
|exit|Signalled when the system is exiting. **Parameter:** none|
|progload|Signalled when a new program is loaded, before execution. In Windows environments, this is called after the EXE and all dependencies are processed. **Parameter:** (string) the EXE filename (not full path)|
|progexit|Signalled when a program exits. **Parameter:** (string) the EXE filename (not full path)|
|update|Signalled whenever a new snapshot of the video screen is completed. **Parameter:** none|
|vsync|Signalled at the start and end of VSYNC. **Parameter:** (integer) 1 for VSYNC start, 0 for VSYNC end.|
|videomode|Signalled whenever the video mode changes. **Parameter:** (integer) mode encoded as `((width << 20) | (height << 8) | depth)`.|

The following notifications are currently defined for DOS environments:

|Notification|Description|
|--|--------------------|
|int16|Signalled whenever an INT 16h call (BIOS keyboard) is made. **Parameter:** (integer) the value of AH. **Return:** a function registered with [hook](#hook) can return true to suppress the call.|
|int21|Signalled whenever an INT 21h call (DOS services) is made. **Parameter:** (integer) the value of AH. **Return:** a function registered with [hook](#hook) can return true to suppress the call.|
|int2f|Signalled whenever an INT 2Fh call (DOS multiplexed services) is made. **Parameter:** (integer) the value of AH. **Return:** a function registered with [hook](#hook) can return true to suppress the call.|
|int33|Signalled whenever an INT 33h call (DOS mouse) is made. **Parameter:** (integer) the value of AX. **Return:** a function registered with [hook](#hook) can return true to suppress the call.|
|mouseirq|Signalled whenever a DOS mouse user polling IRQ is generated. **Parameter:** none.|

The following notifications are currently defined for Windows environments:

|Notification|Description|
|--|--------------------|
|wintitle|Signalled whenever a new window becomes active. **Parameter:** (string) the name of the window.|
|winclass|Signalled whenever a new window becomes active. **Parameter:** (string) the class name of the window.|
|winmodload|Signalled whenever a new module (EXE/DLL) is loaded, before imports are processed. **Parameter:** (string) the filename of the module (not full path).|



## Function descriptions

Below are detailed descriptions and examples of all the functions available in DREAMMScript.


### General-purpose functions

These functions are available to all scripts, both `condition` expressions as well as system scripts.


#### chr
`chr(unicode)`

Parameters:

* **unicode** — integer specifying the Unicode character to generate

Returns a string consisting of the single Unicode character represented by **unicode**.


#### echo
`echo(value[, value...])`

Parameters:

* **value** — string(s) to be output

Outputs one or more values as text to the script log stream.

Each **value** is converted to a string and concatenated into a a final string, which is output as a single line.


#### float
`float(value)`

Parameters:

* **value** — any variable type that you want to convert to a floating-point value

Explicitly coerces **value** into floating-point form:
String values are parsed into floating-point values, and integer values are promoted to floating-point.

The behavior of other value types depends on the particular type.


#### float_from_bits
`float_from_bits(value, size)`

Parameters:

* **value** — an integer value containing a raw floating-point value
* **size** — an integer specifying the size of the floating-point value (either 4 or 8 bytes)

Converts the raw bit pattern contained in **value** to a floating-point value.
**size** specifies whether the bits contain a 4-byte float or an 8-byte double.


#### float_to_bits
`float_to_bits(value, size)`

Parameters:

* **value** — a floating-point value whose raw bit representation you wish to return
* **size** — an integer specifying the size of floating-point value you wish to produce (either 4 or 8 bytes)

Converts the floating-point **value** into its raw bit pattern.
**size** specifies whether to convert it into a 4-byte float or an 8-byte double.


#### hexstr
`hexstr(value[, mindigits])`

Parameters:

* **value** — integer value you wish to represent
* **mindigits** (optional) — integer specifying the minimum number of digits in the output

Converts **value** to an integer and then produces a hexadecimal string.

If **mindigits** is specifed, then the resulting string will have at least **mindigits** digits in it.


#### if
`if(bool, trueval, falseval)`

Parameters:

* **bool** — Boolean value to test
* **trueval** — any variable type that you want to return if **bool** is true
* **falseval** — any variable type that you want to return if **bool** is false

Selects either **trueval** or **falseval** based on whether **bool** evaluates to true or false.


#### int
`int(value)`

Parameters:

* **value** — any variable type that you want to convert to an integer

Explicitly coerces **value** into integral form:
String values are parsed into integers; floating-point values are truncated to integers.

The behavior of other value types depends on the particular type.


#### ord
`ord(string)`

Parameters:

* **string** — string value to operate on

Returns an integer representing the Unicode value of the first character of **string**.

This function is the opposite of [chr](#chr).


#### str
`str(value)`

Parameters:

* **value** — any variable type that you want to convert to a string

Explicitly coerces **value** into string form:
Integer and float values are converted to strings.

The behavior of other value types depends on the particular type.

#### strlen
`strlen(string)`

Parameters:

* **string** — string whose length you wish to query

Returns the length, in characters, of the provided **string**.


#### strmap
`strmap(key, map)`

Parameters:

* **key** — string containing the key to look up
* **map** — string containing the map

Looks up the given **key** in the map string **map**.

The first character of **map** specifies the separator between keys and values in the **map**, and the second character of **map** specifies the separator between entries in the **map**.

For example:

```
val = strmap("bar", "=;foo=1;bar=2")
```

would split the second string into two entries using the second character (semicolon), and would treat each entry as a key/value pair separated by the first character (equal sign).
In this example, the resulting value would be 2.

Note that the format of **map** is well-suited to the [multi-line values](dreammfile.html#multiline) support in .dreamm files:

```
MAP = [[[;  // specifies to insert a ; character after each line
    =       // first character is separator; the ; is inserted after it
    foo=1   // each line has a ; inserted after
    bar=2
]]]

script[example]:
code = strmap("bar", "$$(MAP)");
end
```


#### strrstr
`strrstr(haystack, needle)`

Parameters:

* **haystack** — string you wish to search
* **needle** — string you wish to search for

Returns the position of the last occurrence of **needle** in the string **haystack**.

If **needle** is not found, this function returns -1.


#### strstr
`strstr(haystack, needle[, startpos])`

Parameters:

* **haystack** — string you wish to search
* **needle** — string you wish to search for
* **startpos** (optional) — integer specifying the position within **haystack** to begin searching

Returns the position of the first occurrence of **needle** in the string **haystack**.

If **startpos** is provided, the search starts from that character index; otherwise, the search starts at the beginning of the string.

If **needle** is not found, this function returns -1.


#### strword
`strword(index, string)`

Parameters:

* **index** — integer index of the word to return
* **map** — string containing words to be returned

Returns word number **index** from the given **string**.
Words are assumed to be separated by spaces.


#### substr
`substr(string, start[, length])`

Parameters:

* **string** — string value to extract the substring from
* **start** — integer specifying the first character to start
* **length** (optional) — integer specifying the number of characters to extract

Returns a copy of a substring of **string**, starting at character position **start** and consisting of **length** characters.

If **length** is omitted, the substring includes all characters up to the end of the string.

If **start** is negative, it represents a position from the end of the string; for example, setting **start** to -3 would indicate a position 3 characters from the end.



### Environment functions

These functions provide basic queries that can be used to determine characteristics about the game environment.
These functions are available to all scripts.


#### env_get
`env_get(name)`

Parameters:

* **name** — string providing the name of the environment variable to look up

Returns the current environment string associated with **name**, or an empty string if there is no value defined.

This can be used at initialization time to examine the game’s environment variables.

Note that this reflects the environment as it will be passed to the system when starting the game, and won’t reflect any changes made by the game once it starts running.


#### env_set
`env_set(name, value)`

Parameters:

* **name** — string providing the name of the environment variable to set
* **value** — string containing the new value

Sets the environment string associated with **name** to **value**, replacing any existing value.

This can be used at initialization time to set up or modify the game’s environment variables.

Note that this only affects the environment as it will be passed to the system when starting the game; once the game is running, this function won’t alter the running environment.


#### file_exists
`file_exists(filename)`

Parameters:

* **filename** — string describing the path to the file to test

Returns true if the given **filename** exists in the game’s virtual file system.


#### file_size
`file_size(filename)`

Parameters:

* **filename** — string describing the path to the file to query

Returns the size of **filename** if it is present within the game’s virtual file system; otherwise it returns 0.


#### game_id
`game_id()`

Returns the ID of the currently-running system as a tuple.

The first two components are always present.
The first component is the ID of the game’s `desc` object, while the second component is the ID of the game’s variant object.

If the game has any add-ons, then there are additional components included, one for each addon present.


#### game_running
`game_running()`

Returns true if the system is currently executing.

This is useful to distinguish between the pre-launch and game environments, for scripts that might execute in both situations.


#### is_composite
`is_composite()`

Returns true if the composite video is enabled.


#### is_dos, is_windows, is_fmtowns
`is_dos() || is_windows() || is_fmtowns()`

Returns true if the [system property](#dreamm.html#sysprops) `osenv` corresponds to the given operating system.

These functions are just more friendly ways of querying `prop("osenv")` and dissecting the results.


#### is_game, is_demo, is_installer, is_upgrader
`is_game() || is_demo() || is_installer() || is_upgrader()`

Returns true if the current environment is derived from a variant of the given type.


#### is_hercules, is_ega, is_mcga, is_vga, is_svga
`is_hercules() || is_cga() || is_ega() || is_mcga() || is_vga() || is_svga()`

Returns true if the given video mode is enabled.


#### is_pcjr
`is_pcjr()`

Returns true if the the BIOS ROM contains PCjr fingerprints, and also implies the existence of both 3-voice Tandy/PCjr sound and Tandy/PCjr-style video.


#### is_tandy
`is_tandy()`

Returns true if the the BIOS ROM contains Tandy fingerprints, and also implies the existence of 3-voice Tandy/PCjr sound.
If the `videohw` property is set to `cga`, then `is_tandy()` additionally implies that Tandy 1000-style video output is active.

To check for the classic Tandy video mode, check `is_tandy() && is_cga()`.


#### make_id
`make_id(string)`

Parameters:

* **string** — value to convert into an id

Converts the given **string** to a valid ID that meets the strictest requirements for .dreamm object IDs.


#### prop
`prop(name)`

Parameters:

* **name** — string providing the name of the property you wish to query

Returns the string value of the property **name** in the current environment’s list of system properties.

If **name** doesn’t exist, it will return an empty string.



### Disk and mount functions

These functions let you control the virtual filesystem configuration at the disk or mount level.
Disk and mount functions are available in both pre-launch and in-game environments.

#### disc_insert
`disc_insert(name[, writeprotected])`

Parameters:

* **name** — string describing the name of the disc to insert
* **writeprotected** (optional) — Boolean value indicating whether to insert the disc as write protected

Changes the currently-inserted disc to **name**, setting its read-only status to **writeprotected**.
If **writeprotected** is not specified, the disc is inserted read/write.

This is only applicable if your game description contains [mounts](dreammfile.html#mount) with the `disc` property.

Returns true if a valid disc name was provided, or false otherwise.


#### drive_set_label
`drive_set_label(letter, label)`

Parameters:

* **letter** — string specifying the drive letter of the disc to modify
* **label** — value to return for the volume label

Sets the disc label for the given drive.

Note that the label tracks with the current disc, so if you use disc_insert() to change discs, the label will change along with the set of discs.
This means if you have multiple discs you are swapping between, and the label needs to be different between them, you will need to use [disc_insert](#disc_insert) to select the disc you want to set the label on prior to calling this function.

Returns true if the change was successful, or false otherwise.


#### mount_set_writable
`mount_set_writable(id, writable)`

Parameters:

* **id** — string specifying the id of the mount to modify
* **writable** — Boolean value indicating whether to the mount should be writable

Modifies the writable state of the given mount.
Only mounts that have bracketed ids can be modified in this way.

If the srcpath of the given mount points to the `$(ifsinstallpath)`, then any attempts to enable writing will fail.

Returns true if the change was successful, or false otherwise.



### File functions

These functions let you examine, create, and modify files within the game’s virtual filesystem.
File functions are available in both pre-launch and in-game environments.


#### file_close
`file_close(file)`

Parameters:

* **file** — file object to close

Closes the given **file** object, which must have been opened by [file_create](#file_create) or [file_open](#file_open).

Returns true if **file** was successfully closed.


#### file_copy
`file_copy(destname, srcname[, srcname...])`

Parameters:

* **destname** — string containing path to the target file
* **srcname** — one or more strings containing path(s) to the source file(s)

Copies the contents of the file at **srcname** to a new file at **destname**.

If more than one **srcname** is provided, then the contents of all provided files are concatenated to the result.

This function returns the number of source files it successfully copied.



#### file_crc
`file_crc(filename)`

Parameters:

* **filename** — string containing path to the file whose contents you want a CRC computed for

Loads the file specified by the given **filename** and computes the file’s CRC-32.

If the file is not found, this function will return 0.


#### file_create
`file_create(filename)`

Parameters:

* **filename** — string containing path to the file you wish to create

Attempts to create a new file named **filename**.

If the file already exists, it will be overwritten and truncated.

This function returns a file object; you can test for success by checking `if (file)`.


#### file_create_null
`file_create_null(filename, size)`

Parameters:

* **filename** — string containing path to the file you wish to create
* **size** — integer containing the size of bytes of the file

Creates a temporary “null” file of the given size.
This file does not actually exist, but programs will see it as a file of the given **size**.
The file can be opened and read, but will just return zeros.


#### file_delete
`file_delete(filename[, filename...])`

Parameters:

* **filename** — one or more strings containing path(s) to the file(s) you wish to delete

Deletes one or more files, specified by **filename**.

This function returns the number of files it successfully deleted.



#### file_exists
`file_exists(filename)`

Parameters:

* **filename** — string describing the path to the file to test

Returns true if the given **filename** exists in the game’s virtual file system.


#### file_load_blob
`file_load_blob(filename)`

Parameters:

* **filename** — string containing the path of the file to load

Reads the full contents of **filename** into a [blob object](#blob-objects).

If the file is not found, the size of the resulting blob will be 0.


#### file_load_string
`file_load_string(filename)`

Parameters:

* **filename** — string containing the path of the file to load

Reads the full contents of **filename** into a string.

If the file is not found, this function returns an empty string.


#### file_open
`file_open(filename[, writable])`

Parameters:

* **filename** — string containing the path of the file to open
* **writable** (optional) — Boolean value specifying whether the file is open for write as well as reads

Attempts to open an existing file named **filename**.

By default the file is opened as read-only, but if you pass a **writable** value that evaluates to true, the file will be opened read-write.

This function returns a file object; you can test for success by checking `if (file)`.



#### file_read
`file_read(file, count)`

Parameters:

* **file** — file object to read from
* **count** — integer specifying the number of bytes to read

Reads **count** bytes from the **file** at the current position

The data is returned as a [blob object](#blob-objects); the size of the resulting blob tells you how many bytes were read.


#### file_read_stringz
file_read_stringz(file)`

Parameters:

* **file** — file object to read from

Reads a null-terminated string from **file** at the current position.

If the file contains no nulls, then the entire file contents are read.

Returns the result as a string.


#### file_save
`file_save(filename, [data...])`

Parameters:

* **filename** — string containing the path of the file to create
* **data** (optional) — one or more data items to write to the file

Creates a new file named **filename** and writes the provided **data** to it.

The **data** to write is specified in the same format as for [blob_create](#blob_create).

Returns true if successful, or false on a failure.


#### file_seek
`file_seek(file[, offset[, whence]])`

Parameters:

* **file** — file object to seek within
* **offset** (optional) — integer offset to seek to
* **whence** (optional) — integer describing whether to seek absolutely, from the current position, or from the end

Seeks to a new position within an open **file** object.

If **offset** is not specified, then this function does nothing except return the current file position.

If **whence** is either 0 or not specified, then **offset** is treated as an absolute position.

If **whence** is 1, then **offset** is relative to the current file position.

If **whence** is 2, then **offset** is relative to the current end of file.

This function returns the resulting file position.


#### file_size
`file_size(filename)`

Parameters:

* **filename** — string describing the path to the file to query

Returns the size of **filename** if it is present within the game’s virtual file system; otherwise it returns 0.


#### file_write
`file_write(file, [data...])`

Parameters:

* **file** — file object to write to
* **data** (optional) — one or more data items to write to the file

Writes data to the given **file** at the current position.

The **data** to write is specified in the same format as for [blob_create](#blob_create).

Returns the number of bytes written.


#### path_cat
`path_cat(part, [part...])`

Parameters:

* **part** — one or more strings containing partial paths to assemble

Concatenates each **part** provided, separated by backslashes, into a final path string.



#### path_change
`path_change(path)`

Parameters:

* **path** — string describing the directory to set as current

Changes the current directory to **path**.

Returns true on success, or false on failure.


#### path_create
`path_create(path)`

Parameters:

* **path** — string describing the path to the directory to create

Creates a new directory named **path**.

Returns true on success, or false on failure.


#### path_enumerate
`path_enumerate(pathspec, function)`

Parameters:

* **pathspec** — string describing the file specification to scan for
* **function** — string providing the name of a function to call for each entry

Enumerates all the files present in **pathspec**, by calling **function** for each one.

**pathspec** can be either a directory or filename, and can contain wildcards.

**function** is passed as a string and should be defined as `func enum_callback(filename)`.

Returns the number of files enumerated.


#### path_stem
`path_stem(path)`

Parameters:

* **path** — string containing the path to extract the stem from

Returns the stem (aka filename minus extension) of the given path.



### Blob functions

These functions let you create and manipulate blobs, which are custom objects containing binary data and an optional mask.
Blob functions are available in both pre-launch and in-game environments.


#### blob_create
`blob_create([data[, data...]])`

Parameters:

* **data** (optional) — one or more data items to insert into the blob

Creates a new empty blob object.

If any **data** parameters are provided, they are appended in order to the empty blob, with each parameter treated as follows:

* strings — raw string bytes are appended to the blob
* extended strings — strings beginning with a ` character are extended strings, described below
* blobs — other blob objects are appended in their entirety, including their masks
* positive integers — values are appended at the smallest size that can contain them, either 1, 2, 4, or 8 bytes
* negative integers — indicate one or more “empty” bytes, setting the mask to 0; the absolute value specifies the number of bytes to append

If a string value beginning with a ` character is specified, it indicates an “extended string,” which is a concatenation of one or more of the following special sequences:

|Sequence|Description|
|---|-----------------------|
|`` `b:<value>[,<value>...] ``|Appends one or more comma-separated byte values. Values are decimal values by default unless prefixed by an 0x prefix to indicate they are hexadecimal values.|
|`` `w:<value>[,<value>...] ``|Appends one or more comma-separated little-endian word (2-byte) values. Values are decimal values by default unless prefixed by an 0x prefix to indicate they are hexadecimal values.|
|`` `W:<value>[,<value>...] ``|Appends one or more comma-separated big-endian word (2-byte) values. Values are decimal values by default unless prefixed by an 0x prefix to indicate they are hexadecimal values.|
|`` `d:<value>[,<value>...] ``|Appends one or more comma-separated little-endian dword (4-byte) values. Values are decimal values by default unless prefixed by an 0x prefix to indicate they are hexadecimal values.|
|`` `D:<value>[,<value>...] ``|Appends one or more comma-separated big-endian dword (4-byte) values. Values are decimal values by default unless prefixed by an 0x prefix to indicate they are hexadecimal values.|
|`` `q:<value>[,<value>...] ``|Appends one or more comma-separated little-endian qword (8-byte) values. Values are decimal values by default unless prefixed by an 0x prefix to indicate they are hexadecimal values.|
|`` `Q:<value>[,<value>...] ``|Appends one or more comma-separated big-endian qword (8-byte) values. Values are decimal values by default unless prefixed by an 0x prefix to indicate they are hexadecimal values.|
|`` `h:<hexstream> ``|Appends a series of byte values from the given `<hexstream>`. (This is identical to the old `HEX:` string parsing.) 1 or 2 valid hex characters are consumed for each byte. All non-hex characters are ignored.|
|`` `s:<string> ``|Appends a string value, starting immediately after the colon and ending at either the next `` ` `` character or the end of string. Each character in <string> is appended as-is to the blob.|
|`` `f:<fill> ``|Sets the fill byte for the pad operation, described below. This does not append any data to the stream. The default fill byte is 0.|
|`` `p:<length> ``|Pads the current data out to `<length>` bytes, using the fill byte. Note that the padding only applies to the current string, so if you do ``blob_create("`p:8", "`p:8")``, each string will be padded to 8 bytes and concatenated, resulting in a 16-byte blob.|
|`` `r:<count> ``|Repeats the previous entry <count> times.|
|`` `i:<bytes> ``|Appends <bytes> of “ignore” data (i.e., fills both the data and mask with 0).|

Some examples:

```
// creates a 5-byte blob containing the ASCII representation of the string 'Hello'
blob1 = blob_create("Hello");

// creates an 8-byte blob containing the hex values: 12 34 56 78 9A BC DE F0
blob2 = blob_create("`h:12,34,0x56 78 9A bc DEF0");

// creates a 13-byte blob that contains blob1's contents followed by blob2's contents
blob3 = blob_create(blob1, blob2);

// creates a 16-byte blob: 12 34 78 56 CD AB 09 00 9A 78 56 34 12 00 00 00
// note that multi-byte values are stored little-endian
blob4 = blob_create(0x12, 0x34, 0x5678, 0x9ABCD, 0x123456789A);

// alternate version of blob4 using an extended string
blob4 = blob_create("`b:0x12,0x34`w:0x5678`d:0x9ABCD`q:0x123456789A");

// creates an 11-byte blob with data: CD 21 00 00 00 00 00 00 00 CD 21
//                          and mask: FF FF 00 00 00 00 00 00 00 FF FF
blob5 = blob_create(0xcd, 0x21, -7, 0xcd, 0x21);

// alternate version of blob5 using an extended string
blob5a = blob_create("`b:0xcd,0x21`i:7`b:0xcd,0x21");
```


#### blob_delete
`blob_delete(blob, offset[, size])`

Parameters:

* **blob** — blob object to modify
* **offset** — integer offset within the blob to begin deleting
* **size** (optional) — number of bytes to delete

Deletes **size** bytes from a blob starting at offset **offset**.

If **offset** is negative, **size** bytes are removed from the end of the blob.

If **size** is not specified, the blob is truncated to **offset**.

Returns the resulting blob, which is the modified original (not a copy).


#### blob_extract
`blob_extract(blob, offset[, size])`

Parameters:

* **blob** — blob object to extract from
* **offset** — integer offset within the blob to extract
* **size** (optional) — number of bytes to extract

Returns a new blob that is a subset of an existing **blob**, starting at the given **offset** and being of **size** bytes.

If **offset** is negative, then the final **size** bytes are extracted from the blob.

If **size** is not specified, this function extracts everything from **offset** until the end of the blob.


###### blob_fill
`blob_fill(blob, offset, repeats, data[, data...])`

Parameters:

* **blob** — blob object to modify
* **offset** — integer offset within the blob to write to
* **repeats** — integer number of repetitions of the data to write
* **data** — one or more data items to write into the blob

Writes **repeats** copies of **data** into an existing **blob** at the provided **offset**.

If **offset** is negative, **data** is written starting at the end of the blob.

The size of blob is expanded to fit if necessary.

Note that by setting **repeats** to 1 this function can be used to write data into a blob at any position.

See [blob_create](#blob_create) for a description of how **data** is interpreted.

Returns the resulting blob, which is the modified original (not a copy).


#### blob_find
`blob_find(blob, offset, data[, data...])`

Parameters:

* **blob** — blob object to modify
* **offset** — integer offset within the blob to begin search
* **data** — one or more data items to search for in the blob

Searches for **data** in a **blob**, starting at the provided **offset**.

If **offset** is negative, the search begins at the end of the blob, minus the absolute value of **offset**.

See [blob_create](#blob_create) for a description of how **data** is interpreted.

Returns a byte offset if found, or -1 if not found.


#### blob_insert
`blob_insert(blob, offset, data[, data...])`

Parameters:

* **blob** — blob object to modify
* **offset** — integer offset within the blob to insert at
* **data** — one or more data items to write into the blob

Inserts **data** into an existing **blob** at the provided **offset**.

Existing data after **offset** is shifted to after the newly-inserted **data**.

If **offset** is negative, **data** is appended starting at the end of the blob.

See [blob_create](#blob_create) for a description of how **data** is interpreted.

Returns the resulting blob, which is the modified original (not a copy).


#### blob_mask_fill
`blob_mask_fill(blob, offset, repeats, data[, data...])`

Parameters:

* **blob** — blob object to modify
* **offset** — integer offset within the blob to write to
* **repeats** — integer number of repetitions of the data to write
* **data** — one or more data items to write into the blob

Writes **repeats** copies of **data** into an existing **blob**’s mask at the provided **offset**.

If **offset** is negative, **data** is written starting at the end of the blob.

The size of blob is expanded to fit if necessary.

Note that by setting **repeats** to 1 this function can be used to write data into a blob’s mask at any position.

See [blob_create](#blob_create) for a description of how **data** is interpreted.

Returns the resulting blob, which is the modified original (not a copy).


#### blob_mask_value
`blob_mask_value(blob, offset[, size])`

Parameters:

* **blob** — blob object to read from
* **offset** — integer offset within the blob to read from
* **size** (optional) — integer size of the data to return

Returns the integer value stored in **blob**’s mask at the given **offset** as an integer of the specified **size**.

If **offset** is negative, it is treated as an offset from the end of the blob.

If **size** is not specified, this function returns a single byte.


#### blob_string
`blob_string(blob, offset[, maxlen])`

Parameters:

* **blob** — blob object to read from
* **offset** — integer offset within the blob to read from
* **maxlen** (optional) — integer maximum length of the string

Returns a NULL-terminated string stored in **blob** at the given **offset**, with a maximum length of **maxlen**.

If **offset** is negative, it is treated as an offset from the end of the blob.

If **maxlen** is not specified, the remainder of the blob starting at **offset** until the first 0 byte will be returned.


#### blob_value
`blob_value(blob, offset[, size])`

Parameters:

* **blob** — blob object to read from
* **offset** — integer offset within the blob to read from
* **size** (optional) — integer size of the data to return

Returns the integer value stored in **blob** at the given **offset** as an integer of the specified **size**.

If **offset** is negative, it is treated as an offset from the end of the blob.

If **size** is not specified, this function returns a single byte.



### Notification functions

These functions are used in conjunction with [notifications](#notifications).
They are only available to in-game environments.


#### hook
`hook(notification, function[, parameter])`

Parameters:

* **notification** — string containing the name of the notification to register
* **function** — string specifying the name of the function to call
* **parameter** (optional) — parameter to match against (may be string or integer depending on notification)

Registers the given **function** to be called whenever the specified **notification** is received.

If a **parameter** is provided, then the function will only be called if the notification parameter matches **parameter**.

See the [notifications](#notifications) section for a list of available notifications and their parameters.

> **IMPORTANT:** Functions with names matching any of the standard [notifications](#notifications) are automatically registered as a hook for that notification.


#### script_run_async
`script_run_async(function[, parameter...])`

Parameters:

* **function** — string specifying the name of the function to call
* **parameter** (optional) — one or more parameters to pass to the function

Calls the given function, allowing it to execute asynchronous calls.

**function** is passed to this function as a string, and may take any number of parameters.

The **parameter**s passed here are forwarded on to the function.

Execution of the function proceeds synchronously until a blocking function is executed, at which point control returns to the caller.
Thus, if **function** never makes an asynchronous function call, it will execute synchronously.

This function returns a unique identifier that can be used by the [script_running](#script_running) function to see if the function has completed.


#### script_running
`script_running(id)`

Parameters:

* **id** — integer ID of the asynchronous script

Returns true if the given script has not yet completed.

The **id** passed here must be a value returned from a previous call to [script_run_async](#script_run_async).


#### sleep [blocking]
`sleep(msec)`

Parameters:

* **msec** — integer duration of the sleep, in milliseconds

Suspends execution for **msec** milliseconds.

This is a blocking function; it can only be executed from within an asynchronous script.


#### wait [blocking]
`wait(notification[, parameter])`

Parameters:

* **notification** — string containing the name of the notification to register
* **parameter** (optional) — parameter to match against (may be string or integer depending on notification)

Suspends execution until the specified **notification** is received.

If a **parameter** is provided, execution will only resume if the notification parameter matches **parameter**.

See the [notifications](#notifications) section for a list of available notifications and their parameters.

This is a blocking function; it can only be executed from within an asynchronous script.



### System functions

These functions are used to control system-wide behaviors.
They are only available to in-game environments.


#### system_throttle
`system_throttle([enable])`

Parameters:

* **enable** (optional) — turns system-wide time throttling on if true, or off if false; if this parameter is omitted, the setting remains unchanged

Controls system-wide throttling behavior.
Normally, DREAMM runs such that time in the emulated system ticks by at the same rate as real time.

However, a script may want to temporary “fast forward” emulation to get past something slow or tedious.
To do that, you can call this function with *enable* set to false to tell DREAMM to run as quickly as possible, and then set it back to true when complete.

The return value of this function is the previous throttle setting.
If you call it with no parameters, the current throttle setting remains unchanged, just providing the return value.



### Overlay functions

These functions allow scripts to show messages in overlays.
They are only available to in-game environments.

#### overlay_hide
`overlay_hide(id)`

Parameters:

* **id** — string containing the ID of the overlay to hide

Hides the previously-shown overlay with ID **id**.


#### overlay_show
`overlay_show(id, position, message[, duration])`

Parameters:

* **id** — string containing the ID of the overlay
* **position** — integer specifying either -1 or 1 as the overlay position
* **message** — string containing message to display
* **duration** (optional) — integer specifying how long to show the overlay, in seconds

Displays or updates an overlay.

The **id** parameter provides an ID that is used internally to represent this overlay.
Calling [overlay_show](#overlay_show) with the same ID replaces the existing overlay.
The same ID can be passed to [overlay_hide](#overlay_hide) to hide the overlay.

The **position** parameter specifies whether the overlay should appear at the top (-1) or bottom (1) of the screen.

The **text** parameter specifies the text to display.

Custom images may be embedded within the text by using the escape sequence `!!<filename>[@<scale>]!!`,
where `<filename>` is the name of a PNG file located in the DREAMMPack’s customs directory,
and `<scale>` is an optional scale factor, with 100 being normal scale.

If a **duration** parameter is provided, it auto-dismisses the overlay after the specified number of seconds;
otherwise, the overlay remains onscreen until explicitly hidden.


#### stats_display
`stats_display(string)`

Parameters:

* **string** — string containing the text to display; an empty string removes the display

Enables the display of **string** in the upper-right corner, as part of the statistics display.
This is useful for less-obtrusive running information that you want onscreen at all times.



### Keyboard functions

These functions allow scripts to block and/or simulate keypresses.
They are only available to in-game environments.


#### keyboard_install_hook
`keyboard_install_hook(scancode, function)`

Parameters:

* **scancode** — integer specifying the scancode to respond to
* **function** — string containing the name of the function to call when the key is pressed

Registers a callback **function** to be called whenever the key matching **scancode** is pressed.

Keys registered in this way are blocked from passing through to the emulated machine, so they can be used to add cheats or other helpers.


#### keyboard_lockout
`keyboard_lockout(enable)`

Parameters:

* **enable** — Boolean value indicating the state of the lockout

This function enables or disables a system-wide keyboard lockout.
When enabled, user-intiated keyboard events are ignored.

This can be used in scripts that take over input, in order to prevent the user from messing up typing behaviors.

See also: [input_lockout](#input_lockout).


###### keyboard_type [blocking]
`keyboard_type(text[, interkey[, makebreak]])`

Parameters:

* **text** — string containing the text to type
* **interkey** — integer containing the inter-key delay, in milliseconds
* **makebreak** — integer containing the make-break delay, in milliseconds

Types the specified **text** on the keyboard.

The **text** string can be a normal ASCII string, including mixed case and symbols.
DREAMM presumes the Shift and CapsLock states are both clear when typing.

For more detailed control, direct scancodes can be embedded within the string using the `` `<XX> `` escape sequence, where `<XX>` is a two-character hexadecimal scancode number.
To type a regular `` ` `` character, include a double ` `` ` sequence.

If **interkey** is provided, then it specifies the delay between successive keypresses, in milliseconds.
The default delay is 250ms.

If **makebreak** is provided, then it specifies the delay between the key down and key up signals, in milliseconds.
By default, both are sent immediately, with no delay between.

This is a blocking function; it can only be executed from within an asynchronous script.



### DOS mouse functions

These functions allow scripts to block and/or simulate mouse behaviors in emulated DOS machines.
They are only available to in-game environments.

#### mouse_buttons
`mouse_buttons()`

Returns the current state of the mouse buttons as a bitmask.
Mouse button 0 (left) is bit 0, mouse button 1 (right) is bit 1, etc.


#### mouse_click [blocking]
`mouse_click(button[, duration])`

Parameters:

* **button** — integer specifying the button index
* **duration** — integer specifying the length of the click, in milliseconds

Simulates a mouse button down/up sequence.

**button** specifies the button index, with 0 meaning the left button, 1 the right, etc.

If provided, **duration** controls how long the button is left in the down state, in milliseconds.
The default duration is 250ms.

This is a blocking function; it can only be executed from within an asynchronous script.


#### mouse_force_relative_zero
`mouse_force_relative_zero(enable)`

Parameters:

* **enable** — Boolean value indicating whether to force relative motion to 0

Enables or disables the “forced relative zero” mode.
When this mode is enabled, all attempts by the DOS mouse driver to read relative motion return zero.

This can be used by scripts that take over mouse handling for games, ensuring that the games always see zero motion, under the assumption that the real coordinates are updated elsewhere in the script.


#### mouse_lockout
`mouse_lockout(enable)`

Parameters:

* **enable** — Boolean value indicating the state of the lockout

This function enables or disables a system-wide mouse lockout.
When enabled, user-intiated mouse movement events are ignored.

This can be used in scripts that take over input, in order to prevent the user from messing up mousing behaviors.

See also: [input_lockout](#input_lockout).


###### mouse_move_abs [blocking]
`mouse_move_abs(xcoord, ycoord[, pixpersec])`

Parameters:

* **xcoord** — integer value indicating the target mouse X coordinate
* **ycoord** — integer value indicating the target mouse Y coordinate
* **pixpersec** — integer value indicating movement speed, in pxiels/second

Moves the mouse from its current position to the screen position (**xcoord**, **ycoord**).

> **Note:** mouse coordinates are provided in native DOS mouse driver coordinates.
> Typically, this is a 640×200 grid regardless of the screen resolution, unless otherwise changed by the game.

If provided, **pixpersec** controls the speed of movement, in pixels/second.
The default speed is 320 pixels/second.

This can be used in scripts to position the mouse to a particular spot, for games that query the absolute position of the mouse from the mouse driver.

This is a blocking function; it can only be executed from within an asynchronous script.

See also: [mouse_move_rel](#mouse_move_rel).


###### mouse_move_rel
`mouse_move_rel(xmickeys, ymickeys)`

Parameters:

* **xmickeys** — integer value indicating mouse movement in the X direction
* **ymickeys** — integer value indicating mouse movement in the Y direction

Supplies a one-shot delta movement amount of (**xmickeys**, **ymickeys**) that will be applied to the next relative mouse read.

This can be used in scripts to affect mouse movement for games that query relative mouse movements.

See also: [mouse_move_abs](#mouse_move_abs).


###### mouse_pos_abs
`mouse_pos_abs()`

Returns the current absolute mouse position, as a screen position.
This value is returned as a 2-entry tuple, with the X coordinate in the first entry and the Y coordinate in the second.



### Misc input functions

These functions allow scripts to lock out certain types of inputs.
They are only available to in-game environments.


#### gameport_lockout
`gameport_lockout(enable)`

Parameters:

* **enable** — Boolean value indicating the state of the lockout

This function enables or disables a system-wide gameport (joystick) lockout.
When enabled, user-intiated joystick movement events are ignored.

This can be used in scripts that take over input, in order to prevent the user from messing up input behaviors.

See also: [input_lockout](#input_lockout).


#### input_lockout
`input_lockout(enable)`

Parameters:

* **enable** — Boolean value indicating the state of the lockout

This function enables or disables a system-wide input lockout, affecting keyboard, mouse, and gameport.
When enabled, user-intiated input events are ignored.

This can be used in scripts that take over input, in order to prevent the user from messing up input behaviors.



### Screen scraping functions

These functions query the state of installed scaper objects.
They are only available to in-game environments.


#### scraper_fingerprint
`scraper_fingerprint(region[, flags])`

Parameters:

* **region** — string containing an encoded region definition
* **flags** (optional) — integer containing zero or more flag values

This function creates a fingerprint from the pixels in the given **region**, optionally after applying the specified **flags**.

The currently supported values for **flags** are:

* **0** (default) — no transformations
* **1** (or **MF_COLLAPSE16**) — reduces 256-color pixel values to 16 colors by ORing the top nibble with the bottom nibble; useful for some LucasArts games that play fast and loose with this
* **2** (or **MF_MOUSE**) — loosens match requirements so that only 5/9 tiles must match; this is to account for a user-controlled mouse cursor that might overlap one or more tiles

The **region** parameter is a string describing the region.
It can be generated from within the DREAMM debugger via the `scrape` command, or via the [scraper_region](#scraper_region) function.

The return value is a string fingerprint that can be used in the [scraper_match](#scraper_match) function.
Often this function is used within scripts to output unexpected matches.

Note that for this function (and [scraper_match](#scraper_match)) overlapping rectangles are treated as exclusive OR, meaning that only pixels that are contained within an odd number of rectangles are considered.


#### scraper_match
`scraper_match(region, fingerprints[, flags])`

Parameters:

* **region** — string containing an encoded region definition
* **fingerprints** — string containing one or more fingerprint=val strings, separated by commas
* **flags** (optional) — integer containing zero or more flag values

This function attempts to match pixels in the given **region** against the provided **fingerprints**, optionally after applying the specified **flags**.

The **region** parameter is a string describing the region.
It can be generated from within the DREAMM debugger via the `scrape` command, or via the [scraper_region](#scraper_region) function.

Supported values for **flags** are described in the [scraper_fingerprint](#scraper_fingerprint) function.

The **fingerprints** parameter is a string in the form of a comma-separated list of `<fingerprint>=<id>`.
If the specified fingerprint is the best match for the given **region**, then the return from this function will be the associated id.


#### scraper_read
`scraper_read(region[, flags])`

Parameters:

* **region** — string containing an encoded region definition
* **flags** (optional) — integer containing zero or more flag values

This function attempts to reads the raw pixel values from the given **region** and returns them as a [blob](#blob-objects), optionally after applying the specified **flags**.

The **region** parameter is a string describing the region.
It can be generated from within the DREAMM debugger via the `scrape` command, or via the [scraper_region](#scraper_region) function.

The currently supported values for **flags** are:

* **0** (default) — no transformations; in video modes that are 256-color or less, this function returns raw pixel values, while deeper color modes return RGB values in R-G-B order
* **1** (or **RF_FORCERGB**) — forces all video modes to return pixel values in R-G-B order

The order of pixels is left-to-right, top-to-bottom within each rectangle.
If multiple rectangles are described by **region** then the pixels for each rectangle are concatenated together into a single blob.


#### scraper_region
`scraper_region([region, ] rectangle[, ...])`

Parameters:

* **region** (optional) — string containing a region to append to
* **rectangle** — one or more tuples containing rectangle coordinates

This function defines a new region or appends to an existing region, based on coordinates in the current video mode.
It returns a string representing the new region, which can be used with other scraper functions.

If **region** is specified, then new rectangles are appended to that region; otherwise, a fresh empty region is used as the starting point.

The bounds for each rectangle are specified as a tuple in the order: [ left, top, right, bottom ].
Multiple rectangles can be specified in one command.
Note that the behavior of multiple overlapping rectangles can vary depending on the function.


#### scraper_rects
`scraper_rects(region)`

Parameters:

* **region** — string containing a region to expand

This function returns a tuple of rectangles described by **region**, scaled to the current video mode.
Each rectangle is itself a tuple of coordinates in the order [ left, top, right, bottom ].


#### scraper_string
`scraper_string(*region*, *charset*, *color*[, *flags*])`

Parameters:

* **region** — string containing a region to examine
* **charset** — string containing the name of the character set
* **color** — integer or tuple containing the colors to consider
* **flags** (optional) — integer containing zero or more flag values

This function attempts to identify a string in the given **region** using the provided **charset**.
Only pixels with the specified **color** are considered.
The optional **flags** field lets you control the behavior:

* **0** (default) — default behavior
* **1** (or **SF_HALFWIDTH**) — for 4-bit and lower video modes, combines two neighboring pixels into a single pixel, with the first pixel value in the upper bits and the second pixel value in the lower bits; this is useful for early games that ran in high-resolution with dither patterns as it combines pairs of pixels together for identification purposes
* **2** (or **SF_BGCOLOR**) — treat color matches as inverted, i.e., match pixels that *don’t* match any of the colors; this allows you to specify the background color if it’s easier
* **4** (or **SF_PLACEHOLDERS**) — include placeholder (ASCII 1) characters in the string for unrecognized characters; by default, these are just ignored

The **region** parameter is a string describing the region.
It can be generated from within the DREAMM debugger via the `csid` command.

The **charset** parameter must specify a valid charset as defined in the game’s .dreamm file, or one of the built-in charsets: **8x8**, **8x14**, **9x14**, **8x16**, **9x16**, or **system**.
The **system** charset is special in that it selects one of the other built-in charsets based on the current video mode (useful for text mode scraping).

> **Note:** Built-in fonts can be subsetted by specifying the name followed by the list of character indices to include in brackets `[]` afterwards.
> Both ranges and individual characters are supported, and all numbers are specified as hexadecimal numbers.
> For example, `8x8[30-3f+40-5f+61+63]` specifies to include characters in the 0x30-0x3F range, plus the characters in the 0x40-0x5F range, plus the characters 0x61 and 0x63.

The **color** parameter specifies the color(s) that are included.
For video modes above 8-bit, there can be only a single color, described by the low 24 bits in R-G-B order.
For other video modes, up to 8 colors can be included for consideration, specified as a tuple.
For example, to specify both colors 2 and 4, provide a **color** of [2, 4].



### Video functions

These functions query or control the state of the video output.
They are only available to in-game environments.

#### video_size
`video_size()`

Returns a tuple containing information about the current video mode.
There are 5 entries in the tuple: [ pixel_width, pixel_height, bits_per_pixel, text_columns, text_rows ].


#### video_suppress
`video_suppress(enable)`

Parameters:

* **enable** — Boolean value indicating the new suppression state

This function enables or disables a video output.
For example, it can be used to hide short-lived screens while selections are made.


#### video_text
`video_text()`

Returns true if the current video mode is a text mode.



### Floppy functions

These functions allow for loading/saving raw floppy sectors.
They are only available to in-game environments.

#### floppy_track_format
`(1) floppy_track_format(drive, tracknum, headnum, sectors)`

`(2) floppy_track_format(drive, tracknum, headnum, formatinfo)`

Parameters:

* **drive** — string path to drive root, e.g. "A:"
* **tracknum** — integer track number
* **headnum** — integer head (side) number
* **sectors** (1) — integer count of the number of sectors to lay out on the track
* **formatinfo** (2) — [blob](#blob-objects) containing raw formatting info, in 4-byte chunks

(1) Formats the track **tracknum** on side **headnum** of the floppy mounted in **drive** with the specified number of **sectors**.

(2) Formats the track **tracknum** on side **headnum** of the floppy mounted in **drive**, using the provided raw **formatinfo**. The **formatinfo** is a blob describing the track layout and consists of a sequence of 4 bytes for each sector.
These 4 bytes are the raw data passed to the floppy controller and are, in order: track, head, sector number, sector size (typically 2).

These two examples are equivalent:

```
// format track 4, side 1, with 8 sectors
floppy_track_format("A:", 4, 1, 8);

// same deal but passing low-level formatting info
floppy_track_format("A:", 4, 1, blob_create(4, 1, 1, 2,
                                            4, 1, 2, 2,
                                            4, 1, 3, 2,
                                            4, 1, 4, 2,
                                            4, 1, 5, 2,
                                            4, 1, 6, 2,
                                            4, 1, 7, 2,
                                            4, 1, 8, 2));
```


#### floppy_sector_load
`floppy_sector_load(drive, tracknum, headnum, sectornum)`

Parameters:

* **drive** — string path to drive root, e.g. "A:"
* **tracknum** — integer track number
* **headnum** — integer head (side) number
* **sectornum** — integer sector number

Fetches the raw floppy track specified by the **drive**/**tracknum**/**headnum** combination and returns sector **sectornum** from it.

Data is returned as a [blob](#blob-objects).
If unable to load the sector, an empty blob will be returned.


#### floppy_sector_save
`floppy_sector_save(drive, tracknum, headnum, sectornum, blob)`

Parameters:

* **drive** — string path to drive root, e.g. "A:"
* **tracknum** — integer track number
* **headnum** — integer head (side) number
* **sectornum** — integer sector number
* **blob** — a [blob](blob-objects) containing the data to write

Writes the given **blob** to the **sectornum** on the floppy track described by the **drive**/**tracknum**/**headnum** combination.

Returns true if successful; false otherwise.



### CPU functions

These functions allow for querying or setting the current CPU state.
They are only available to in-game environments.


#### cpu_copymem
`cpu_copymem(destaddr, srcaddr, size)`

Parameters:

* **destaddr** — integer destination address for the copy
* **srcaddr** — integer source address for the copy
* **size** — integer count of bytes to copy

Copies **size** bytes from CPU memory at virtual address **srcaddr** to virtual address **dstaddr**.


#### cpu_crcmem
`cpu_crcmem(address, size)`

Parameters:

* **address** — integer starting address of region to CRC
* **size** — integer count of bytes to CRC

Computes and returns the CRC-32 of size bytes from CPU memory at virtual address address.


#### cpu_cs, cpu_ds, cpu_es, cpu_fs, cpu_gs, cpu_ss
`cpu_cs() / cpu_ds() / cpu_es() / cpu_fs() / cpu_gs() / cpu_ss()`

Returns the current value of the given segment selector.


#### cpu_csbase, cpu_dsbase, cpu_esbase, cpu_fsbase, cpu_gsbase, cpu_ssbase
`cpu_csbase() / cpu_dsbase() / cpu_esbase() / cpu_fsbase() / cpu_gsbase() / cpu_ssbase()`

Returns the current base of the given segment.


#### cpu_eax, cpu_ebx, cpu_ecx, cpu_edx, cpu_esi, cpu_edi, cpu_ebp, cpu_esp
`cpu_eax() / cpu_ebx() / cpu_ecx() / cpu_edx() / cpu_esi() / cpu_edi() / cpu_ebp() / cpu_esp()`

Returns the current value of the general purpose register specified.
To access 8-bit or 16-bit portions of registers, simply mask the results.


#### cpu_findmem
`cpu_findmem(address, size, data[, data...])`

Parameters:

* **address** — integer starting address of region to search
* **size** — integer count of bytes to search
* **data** — one or more data items to serach for

Searches **size** bytes of CPU memory starting at **address** for the pattern specified by **data**.

The **data** to search for is specified in the same format as for [blob_create](#blob_create).
Masks are respected when searching, so wildcards can be used.


#### cpu_install_hook
`cpu_install_hook(address, function)`

Parameters:

* **address** — integer address of code to break on
* **function** — string contianing the name of the script function to call

Installs a breakpoint at **address** that will call **function** when reached.


#### cpu_protected
`cpu_protected()`

Returns true if the CPU is currently running in protected mode.


#### cpu_readmem
`cpu_readmem(address, size)`

Parameters:

* **address** — integer address of memory to read from
* **size** — integer number of bytes to read

Reads **size** bytes from CPU memory at virtual address **address**.

If **size** is 1, 2, 4, or 8, the value is returned as an integer; otherwise, it is returned as a [blob](#blob-objects).


#### cpu_set_eax, cpu_set_ebx, cpu_set_ecx, cpu_set_edx, cpu_set_esi, cpu_set_edi, cpu_set_ebp, cpu_set_esp
`cpu_set_eax(value) / cpu_set_ebx(value) / cpu_set_ecx(value) / cpu_set_edx(value) / cpu_set_esi(value) / cpu_set_edi(value) / cpu_set_ebp(value) / cpu_set_esp(value)`

Parameters:

* **value** — integer value to set the given register to

Sets the value of the given general purpose register.


#### cpu_writemem
`cpu_writemem(address, size, data)`

`cpu_writemem(address, blob)`

Parameters:

* **address** — integer address of memory to write to
* **size** — integer number of bytes to write
* **data** — integer value to write
* **blob** — blob of data to write

The first form writes the **data** value to CPU memory at virtual address **address**, occupying **size** bytes.
**size** can be 1, 2, 4, or 8 bytes.

The second form writes an arbitrary [blob](#blob-objects) of data to CPU memory at virtual address **address**.
If the blob contains a mask, the mask is used when applying the data.



### CD-DA functions

These functions query or control playback of CD digital audio.
They are only available to in-game environments.


#### cdda_lba_to_track
`cdda_lba_to_track(lba)`

Parameters:

* **lba** — integer specifying LBA address to convert

Converts the provided linear block address **lba** to a track number (1-99).

Invalid **lba** values return 0.


#### cdda_measure_silence
`cdda_measure_silence(track)`

Parameters:

* **track** — integer specifying the audio track to examine

Scans the audio data for track number **track** to find the first non-zero sector.

Returns the track-relative sector index of the first non-zero sector.


#### cdda_play
`cdda_play(lbastart, lbastop)`

Parameters:

* **lbastart** — integer specifying the starting audio playback position
* **lbastop** — integer specifying the ending audio playback position

Begins audio playback at **lbastart**, stopping at **lbastop**.


#### cdda_set_offset
`cdda_set_offset(sectors)`

Parameters:

* **sectors** — integer specifying the sector offset

Sets the global audio playback offset to **sectors**, meaning that all future play requests will be implicitly offset by the provided amount.


#### cdda_status
`cdda_status()`

Returns 1 if CD audio is currently playing, 0 if CD audio is stopped or paused, or -1 if there is no CD audio available.


#### cdda_track_to_lba
`cdda_track_to_lba(track)`

Parameters:

* **track** — integer specifying the track number to convert

Returns the linear block address of the start of **track**.

Invalid **track** values return 0.



### DOS functions

These functions are specific to DOS systems.
They are only available to in-game environments.


#### dos_psp
`dos_psp()`

Returns the segment index of the current program’s PSP.



### Windows functions

These functions are specific to Windows systems.
They are only available to in-game environments.


#### winactive
`winactive()`

Returns a handle to the currently active window.

#### wincontext_get
`wincontext_get()`

Returns a handle to the currently executing process context.


#### wincontext_set
`wincontext_set(process)`

Parameters:

* **process** — integer (handle) or string (name) of process whose context we want

Sets the currently active process context to **process**, which can be specified either by handle or by name.


#### wincontrol_click
`wincontrol_click(id[, window])`

Parameters:

* **id** — integer specifying the control ID
* **window** (optional) — string specifying the title of the window containing the control

Simulates a click on the control specified by **id**.

If **window** is specified, DREAMM looks for the control in the provided window; otherwise it looks in the active window.


#### winregistry_import_file
`winregistry_import_file(filename)`

Parameters:

* **filename** — string containing the path to the file to import

Reads the contents of the .REG file at **filename** and imports those entries into the current registry.

The .REG file is interpreted as a standard Windows Registry file, with two minor extensions:

* Registry keys are recursively created. This means you don’t need to provide empty keys leading up to the current key.
* You can provide values that only get written if the value doesn’t already exist by using `=?` instead of `=`. For example `"WindowHeight"=?dword:000001e0` will only write the WindowHeight value if it’s not already present. This can be used to set default values that the user can later override.



#### winregistry_import_raw
`winregistry_import_raw(string)`

Parameters:

* **string** — string containing the contents of a .REG file

Treats **string** as a .REG file and imports those entries into the current registry.

Note that this registry string supports the same extensions described in [winregistry_import_file](#winregistry_import_file).


#### winmodule_base
`winmodule_base(module)`

Parameters:

* **module** — string containing the name of the module

Returns the image base for the given **module**, which can be specified either by handle or by name.


#### winmodule_size
`winmodule_size(module)`

Parameters:

* **module** — string containing the name of the module

Returns the in-memory size of the given **module**, which can be specified either by handle or by name.
