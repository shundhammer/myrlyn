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


#include <QElapsedTimer>

#include "Exception.h"
#include "Logger.h"
#include "utf8.h"
#include "GamePatterns.h"

#define VERBOSE_GAME_PATTERNS  0


GamePatterns * GamePatterns::_instance = 0;


GamePatterns::GamePatterns()
{
    logDebug() << "Creating GamePatterns instance" << endl;
    readGamePatterns();
}


GamePatterns::~GamePatterns()
{
    // NOP
}


GamePatterns *
GamePatterns::instance()
{
    if ( ! _instance )
    {
        _instance = new GamePatterns();
        CHECK_NEW( _instance );
    }

    return _instance;
}


bool
GamePatterns::contains( const QString & pkgName )
{
    return instance()->packageNames().contains( pkgName );
}


void
GamePatterns::clear()
{
    _packageNames.clear();
    _patternNames.clear();
}


void
GamePatterns::readGamePatterns()
{
    clear();

    QElapsedTimer timer;
    timer.start();

    for ( ZyppPoolIterator it = zyppPatternsBegin();
          it != zyppPatternsEnd();
          ++it )
    {
        ZyppPattern pattern = tryCastToZyppPattern( (*it)->theObj() );

        if ( ! pattern )
            continue;

        // The pattern name is not translated, so we can safely use it here.
        //
        // The user only ever gets to see a pattern's summary (in the pattern
        // list) and description (as a tooltip in the pattern list), so those
        // are the translated; the name is not, it's just an internal
        // identifier.

        QString patternName = fromUTF8( pattern->name() );

        if ( patternName.contains( "games", Qt::CaseInsensitive )
             && ! patternName.startsWith( "texlive" ) )
        {
            logInfo() << "Reading game pattern " << patternName << endl;

            _patternNames << patternName;
            readPatternContent( pattern );
        }
    }

    logInfo() << _packageNames.size() << " game names read from "
              << _patternNames.size() << " patterns"
              << endl;

    logInfo() << "Reading game patterns finished after "
              << timer.elapsed() / 1000.0 << " sec"
              << endl;
}


void
GamePatterns::readPatternContent( ZyppPattern pattern )
{
    zypp::Pattern::Contents contents( pattern->contents() );

    for ( zypp::Pattern::Contents::Selectable_iterator it = contents.selectableBegin();
          it != contents.selectableEnd();
          ++it )
    {
        QString name = fromUTF8( (*it)->name() );

        if ( name.startsWith( "patterns-" ) )
        {
#if VERBOSE_GAME_PATTERNS
            logDebug() << "  -- Ignoring " << name << endl;
#endif
            continue;
        }

#if VERBOSE_GAME_PATTERNS
        logDebug() << "  ++ Adding pkg name " << name << endl;
#endif
        _packageNames.insert( name );
    }
}
