/*  ---------------------------------------------------------
               __  __            _
              |  \/  |_   _ _ __| |_   _ _ __
              | |\/| | | | | '__| | | | | '_ \
              | |  | | |_| | |  | | |_| | | | |
              |_|  |_|\__, |_|  |_|\__, |_| |_|
                      |___/        |___/
    ---------------------------------------------------------

    Project:  Myrlyn Package Manager GUI
    Copyright (c) Stefan Hundhammer <Stefan.Hundhammer@gmx.de>
    License:  GPL V2 - See file LICENSE for details.

 */


#ifndef GamePatterns_h
#define GamePatterns_h

#include <QSet>
#include <QString>
#include "YQZypp.h"


/**
 * Singleton class for the content of all game patterns.
 *
 * This is meant to cache the names of packages that are very likely to be
 * games (or auxiliary packages for games), even without having the RPM group
 * tag "Amusements/Games" which fell out of use in openSUSE Linux a long time
 * ago. Some packages still have the RPM group tag, some don't.
 *
 * But most desktop environments (KDE Plasma, GNOME) have a pattern for games
 * that are related to them, or at least to their GUI toolkit (Qt, Gtk). This
 * class collects the name of those packages so other classes like PkgCategory
 * can use them to determine if a package is known to be a game.
 **/
class GamePatterns
{
protected:

    /**
     * Constructor. Use the static instance() method instead.
     **/
    GamePatterns();

    /**
     * Destructor. Use the clear() method instead if needed.
     **/
    virtual ~GamePatterns();

public:

    /**
     * Return the singleton instance of this class.
     * Create it if it doesn't exist yet, and read the game patterns.
     **/
    static GamePatterns * instance();

    /**
     * Return 'true' if any of the game patterns contains a package named
     * 'pkgName', 'false' if not.
     **/
    static bool contains( const QString & pkgName );

    /**
     * Clear all content.
     **/
    void clear();

    /**
     * Read the game patterns to fill this class with content.
     * This is done automatically when the singleton is created.
     **/
    void readGamePatterns();

    /**
     * Return the names of all package that were found in the game patterns.
     **/
    const QSet<QString> & packageNames() const { return _packageNames; }

    /**
     * Return the names of all game patterns that were read.
     **/
    const QStringList & patternNames() const { return _patternNames; }


protected:

    /**
     * Read the content of 'pattern' and add each name that doesn't start with
     * 'patterns-' to _packageNames.
     **/
    void readPatternContent( ZyppPattern pattern );


    //
    // Data members
    //

    static GamePatterns * _instance;

    QSet<QString> _packageNames;
    QStringList   _patternNames;
};


#endif  // GamePatterns_h
