# Myrlyn Help Center

_Author: Stefan Hundhammer (GitHub: @shundhammer)_


This is the landing page for help topics around the Myrlyn package manager GUI.


<img height="150" src="https://raw.githubusercontent.com/shundhammer/Myrlyn/refs/heads/master/src/artwork/Myrlyn.svg">


## Permissions and Privileges

_[↗ Go to topic](permissions.md)_

- Why do I need root privileges for Myrlyn?

- Myrlyn without root privileges: Read-only mode
  - Exploring packages
  - Experimenting without danger
  - Limitations


### How to Get Root Privileges

- sudo / myrlyn-sudo
  - sudo -E
  - Help menu entries / dropping privileges
- kdesu / gnomesu


### How to Configure sudo for Your Normal User Account

- Needed packages
- Adding your user account to the wheel group
- Root password or your normal user account's password?

-------------------------


## Customization

_[↗ Go to topic](customization.md)_

### Changing Desktop Settings for the Root User

- Why do I need that?
- No root password configured?
- Logging into the root user's desktop
- Using qt6ct
  - Setting QT_QPA_PLATFORMTHEME
  - Using myrlyn-sudo.conf
- Checking the log


### Customization FAQs

- [↗ Font size](font-size.md)

- [↗ GUI scaling](gui-scaling.md)

- [↗ Dark theme](dark-theme.md)


-------------------------

## Updates

_[↗ Go to topic](updates.md)_

- What's in the package list?
- The difference between up and dup
  - Up
  - Dup
  - Point releases vs. rolling releases
  - Update rules
  - Patches vs. updates
- Checkmarks and sad faces
- Dependency resolver state


### Third-Party Repos and Updates

_[↗ Go to topic](third-party-repos.md)_

- Packages from third-party repos causing dependency problems
- Excluding third-party repos from dup / up



## Package Search

_[↗ Go to topic](search.md)_

- Search modes
- Auto search mode
- Default for auto search mode
- Searching in RPM provides, requires, recommends


## Patterns

_[↗ Go to topic](patterns.md)_

- The idea behind patterns
- Building blocks
- What is a pattern technically?


### Anatomy of a Pattern Pseudo-Package

(for nerds)
  
_[↗ Go to topic](pattern-anatomy.md)_

  - In Myrlyn
  - With zypper
  - With an rpm command line


## Installation Summary

_[↗ Go to topic](inst-summary.md)_

- The general idea
- Managing huge updates
  - Check for auto-installed packages
  - Check for auto-deleted packages


## App Explorer View

_[↗ Go to topic](app-explorer.md)_

- The general idea
  - Motivation: The numbers game
  - Focusing on the interesting packages
  - The App Explorer

- What makes a package an app?
- Used toolkits and technologies
- Games


## Package Classification View

_[↗ Go to topic](classification.md)_

- Orphaned packages
- Unneeded packages
- Retracted packages


## Repositories View

_[↗ Go to topic](repos-view.md)_

- Filtering by one repository
- Protect all / un-protect all
- Secondary filters
  - All packages
  - Installed packages
  - Not installed packages
  - Search
  - Status

- Versions details view
  - Package versions
  - Architectures
  - Repositories and vendors
    - Checking package vendors for consistency
  - Multiversion packages


## Managing Repositories

- [Issue #106: Repository Management](https://github.com/shundhammer/myrlyn/issues/69)
- Using a local directory as repository:
  [Issue #106 comment #3](https://github.com/shundhammer/myrlyn/issues/69#issuecomment-3491286166)


## Best Practices

_[↗ Go to topic](best-practices.md)_

- Do many small changes, not one huge change
  - Updates
- Be prepared to start over
- Handling dependency problems


## Miscellaneous

_[↗ Go to topic](misc.md)_

- Status taboo and protected
- Zypp history


-----------------

## Feedback and Errors in This Document

Please use the GitHub issue tracker or a pull request.
For short comments, feedback and emojis, there is already
[issue #169](https://github.com/shundhammer/myrlyn/issues/169).

Please do not send personal mail, so that all communication remains public and
recorded, and other users can benefit from answers.
