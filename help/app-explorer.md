# Myrlyn Help: App Explorer View

_Author: Stefan Hundhammer (GitHub: @shundhammer)_

_Up: [↗ Help Center](help-center.md)_

 <img width="1000" src="https://raw.githubusercontent.com/shundhammer/myrlyn/refs/heads/master/screenshots/Myrlyn-19-app-explorer-view.png">

-------------------------


This is about Myrlyn's "App Explorer" view. If you don't see it, use the "View"
button at the left of the open tabs, then "App Explorer".


## The General Idea

### Motivation: The Numbers Game

At the time of this writing, openSUSE Tumbleweed has more than 52,000 packages:
Switch to the "Repositories" view, click on the "OSS" repo and look at the
"Results" count below the package list.

Your system has probably about 3,000 of those packages installed (select
"@System" from the repos list); a carefully hand-crafted selection made by the
release managers. But what about the remaining packages? Which ones of them
might be useful for you?

Scrolling through them all to read their description is unrealistic; you can do
that for hours and still not get beyond the first 3%.

You can try the "Patterns" view where they are broken down by topic (GNOME
Desktop, KDE Plasma Desktop, all the development patterns), but you will find
that most patterns contain sub-patterns as building blocks, and not all of them
are visible to the user. Switching the details views below the package list to
"Dependencies" and looking at the "Recommends" and "Suggests" gives you more
names, but no description or summary for any of them; this is not very helpful.


### Focusing on the Interesting Packages

If you are new to openSUSE or to Linux in general, you probably don't know what
all those packages are. You want to explore those that you can use as a normal
user in your graphical desktop environment like KDE Plasma, GNOME, Xfce or
whichever one you choose to use; applications that you can start from your
desktop environment's "Start" menu or launcher, not shell utilities like `ls`,
`cp`, `grep`, but the "big" ones; an office suite, a vector drawing program, a
photo editor, a video editor, things like that.

You can use the app store of your desktop environment, but it will probably
only recommend the apps that are written for that specific desktop environment,
not a counterpart designed for another one. But maybe that other one is better;
you can only know if you try.

So you need a way to see only the apps, not all those shared library packages
(Tumbleweed has about 12,000 of them), font packages (TW: ~1,250), TeX packages
(TW: ~9,700) and whatever other types of packages are populating the repos. Not
that you don't want or need some of them in general; but they are not helpful
to get an overview of what apps come with your Linux.


### The App Explorer

This is where Myrlyn's _App Explorer_ view comes in: It shows _only_ apps
(including games), not all the related packages. The apps packages will
automatically pull in the shared libraries, fonts and other auxiliary packages
that they require when you mark the app for installation.

But first you have to _find_ the apps that you are interested in.

The _App Explorer_ breaks down all available apps by the user interface (UI)
toolkits that they use; this is what the tree in the left panel does. You can
see "GUI Apps" that are broken down further into "Qt / KDE" (used by KDE
Plasma), "Gtk" (used by GNOME, Xfce and other desktops), "Low-Level Graphics",
and even "TUI Apps (NCurses)", i.e., text mode apps that still have their place
in this day and age. And there is a large section "Other" that either have
their own custom UI toolkit, or it couldn't be detected.

Because detecting is what the _App Explorer_ does: For the most part, it does
not rely on manually curated lists of apps and their technologies, but it looks
at the app package's _dependencies_ (switch to the "Dependencies" view below
the package list) what shared library packages it requires; Qt, KDE (more
precisely KF6xy libraries), Gtk or other known toolkits.

This works great in the majority of cases, but not in all; this is why there is
the "Other" section.


## What Makes a Package an App?

So, what designates a package an app? It's `Provides:` dependencies:

- `Provides: application()` means that this is indeed an app.

- `Provides: application(appname.desktop)` defines the `.desktop` file that
  will appear in the desktop environment's "Start" menu or launcher. If the app
  is installed, the "Description" view also shows its icon. An app package can
  have several `.desktop` files, one for each menu item.

You can even use this in the "Search" view to manually search for apps: Switch
"Search Mode" to "Auto", check the "RPM Provides" checkbox and uncheck all
other "Search In" fields. Enter `=application()` in the search field and click
the "Search" button.


## Used Toolkits and Technologies

In the first three of the details views below the package list, you can see the
package category ("[GUI App]", "[Game]") as well as the detected toolkits and
technologies: "[Qt6]", "[Gtk3]", "[OpenGL]", "[NCurses]" etc.

This is not perfect; it depends on the programming language that the app
package uses, and what "bindings" to the toolkits are available and used. And
it might still fail if the app package has its own library package as its sole
"Requires" dependency, and only that other package has the real "Requires"
dependencies to the relevant GUI toolkits.

The _App Explorer_ has a manually maintained exceptions list for such cases,
but this is no 100% solution. In particular, the _App Explorer_ does not
(cannot) use the libzypp _dependency resolver_ for that purpose; this would be
forbiddingly expensive in terms of performance.

The progress bar that you see flashing by when you open the _App Explorer_ the
first time after starting Myrlyn shows you how long it takes with the simple
approach: Roughly 1-2 seconds for the ~52,000 packages that it has to check.


### Toolkit Examples

- Qt, KDE, Gtk are the GUI toolkits of the "big" desktops.

- Athena 3D, Athena, Tk (from Tcl/Tk) are older toolkits that are still in use
  for legacy apps. Some of them (Athena 3D) look reasonably modern, others
  (Athena, Tk) don't. But this is just the optics; it doesn't mean that the app
  is completely outdated.

- Low-Level Graphics:

  - [SDL](https://www.libsdl.org/) (_Simple DirectMedia Layer_): This is
    "a cross-platform development library designed to provide low level access
    to audio, keyboard, mouse, joystick, and graphics hardware via OpenGL and
    Direct3D. It is used by video playback software, emulators, and popular
    games."

    It's surprisingly little-known because it just does its thing reliably.

  - [Cairo](https://www.cairographics.org/): "Cairo is a 2D graphics library
    with support for multiple output devices. Currently supported output
    targets include the X Window System (via both Xlib and XCB), Quartz, Win32,
    image buffers, PostScript, PDF, and SVG file output."

  - [Vulkan](https://en.wikipedia.org/wiki/Vulkan), see also its
    [home page](https://vulkan.org/):
    "Vulkan is a cross-platform API and open standard for 3D graphics and
    parallelized computing. It was intended to address the shortcomings of
    OpenGL."

  - [OpenGL](https://en.wikipedia.org/wiki/OpenGL) "is a cross-language,
    cross-platform application programming interface (API) for rendering 2D and
    3D vector graphics. The API is typically used to interact with a graphics
    processing unit (GPU), to achieve hardware-accelerated rendering."

  - libX11 (in this context) is low-level 2D graphics on the X11 / Xorg
    platform.

  - [NCurses](https://en.wikipedia.org/wiki/Ncurses) is an advanced text mode
    on the Linux console, in terminal windows like `xterm`, `konsole`,
    `gnome-terminal`, `xfce4-terminal` as well as old physical terminals. It's
    still there, it still works, it's still useful.

    And believe it or not, there are even awesome games that use this
    technology for games that you wouldn't believe are text mode. PacMan,
    Tetris, Space Invaders, the Chinese "Go" game, anyone? Try it.


## Games

openSUSE comes with a surprisingly large number (~250) of free games. They are
not the big ones that you can purchase and play on platforms like _Steam_; but
some of them (e.g., _0ad_) are a lot more professional and better looking than
you might expect. And they are free.

Others are just for casual play, or for kids. Some look quite dated, but they
can still be fun.

Games are to a large extent also "just" apps that have entertaining
content. Many of them also have a `.desktop` file so you can start them from
the desktop environment's "Start" menu or launcher; but not all of them.

So, how can a package be identified as a game?

Myrlyn's _App Explorer_ uses two different strategies:

- Packages that have an _RPM Group_ tag (see the "Technical Data" details view)
  that puts them into the "Amusement/Games" subtree of the old RPM groups
  hierarchy. Those RPM group tags used to be manually assigned, but they have been
  deprecated for many years now, so many packages don't have such a tag at all
  anymore. But a lot of games in particular still have them, so the _App
  Explorer_ checks them.

- Packages that are in a _pattern_ that has "games" in its name. Those patterns
  are typically sub-patterns of one of the major desktop environments, so they
  don't appear directly in the list.

In either case, there are lots of exceptions: There are game launchers that
just lead you to a gaming platform on the Internet, there are game engines that
you can't use directly, there are _emulators_ to run old games from a hardware
gaming console. Those should not be listed as games in the _App Explorer_.

On the other hand, there are games that have neither an "Amusement/Games" RPM
group tag, nor are they in any "games" pattern. For many of those, there is a
list of exception rules in the _App Explorer_.

This is all not perfect; it's just heuristics. But it gives you access to some
250 games that you might otherwise have missed completely.

The complete rules are here in Myrlyn's
[PkgCategory class](https://github.com/shundhammer/myrlyn/blob/master/src/PkgCategory.cc).
This should be easy enough to understand even if you are not a C++ developer.


-------------------------

_Next: [↗ Package Classification View](classification.md)_
  &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
_Previous: [↗ Installation Summary](inst-summary.md)_
