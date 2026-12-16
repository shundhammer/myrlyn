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


#include <math.h>         // ceil()
#include <unistd.h>       // usleep()
#include <QElapsedTimer>

#include "utf8.h"
#include "Logger.h"
#include "MyrlynApp.h"
#include "YQZypp.h"
#include "PkgCategoryCache.h"



PkgCategoryCache::PkgCategoryCache( QObject * parent ):
    QObject( parent )
{
    logInfo() << "sizeof( PkgCategory ): " << sizeof( PkgCategory ) << endl;
}


PkgCategoryCache::~PkgCategoryCache()
{
    clear();
}


PkgCategory
PkgCategoryCache::category( const QString & pkgName )
{
    return _cache.value( pkgName );
}


PkgCategory
PkgCategoryCache::category( ZyppSel sel )
{
    if ( ! sel )
        return PkgCategory();  // invalid
    
    return category( fromUTF8( sel->name() ) );
}


void
PkgCategoryCache::clear()
{
    logDebug() << "Clearing PkgCategoryCache" << endl;

    _cache.clear();
}


void
PkgCategoryCache::preloadFromZyppPool()
{
    QElapsedTimer timer;
    timer.start();

    float progressPercent   = 5.0; // Progress update every 'progressPercent'
    long  poolSize          = (long) zyppPool().size();
    long  progressIncrement = ceil( poolSize * progressPercent / 100.0 );
    long  nextProgress      = progressIncrement;
    int   count = 0;

    logDebug() << "Pool size: "  << poolSize << " selectables" << endl;

    for ( ZyppPoolIterator it = zyppPkgBegin();
          it != zyppPkgEnd();
          ++it, ++count )
    {
        ZyppSel sel = *it;
        PkgCategory pkgCategory( sel );

        if ( pkgCategory.isApp() || pkgCategory.isGame() )
        {
            QString name = fromUTF8( sel->name() );
            _cache.insert( name, pkgCategory );

            // logVerbose() << "Caching pkg " << name << endl;
        }

        if ( count > nextProgress )
        {
            int percent = ( 100.0 * count ) / poolSize;
            nextProgress += progressIncrement;
            // logVerbose() << "progress: " << percent << "% count: " << count << endl;

            emit progress( percent );

            if ( MyrlynApp::isOptionSet( OptSlowAppCache ) )
                usleep( 150 * 1000 ); // microseconds
        }
    }

    logInfo() << "PkgCategoryCache preload finished after "
              << timer.elapsed() / 1000.0 << " sec"
              << endl;

    logInfo() << size() << " apps and games in the cache" << endl;
}

