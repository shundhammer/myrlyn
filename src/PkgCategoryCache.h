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


#ifndef PkgCategoryCache_h
#define PkgCategoryCache_h


#include <QObject>
#include <QString>
#include <QMap>

#include "PkgCategory.h"


class PkgCategoryCache: public QObject
{
    Q_OBJECT

public:

    /**
     * Constructor for an empty (!) package category cache.
     * Use 'preload()' to load all content from the Zypp pool.
     **/
    PkgCategoryCache( QObject * parent = 0 );

    /**
     * Destructor.
     **/
    virtual ~PkgCategoryCache();

    /**
     * Preload the cache with all selectables from the Zypp pool.
     * This will send periodic 'progress()' signals while loading.
     *
     * Notice that this may only cache the package categories of "interesting"
     * packages like only apps and games and no packages whose category can't
     * be determined.
     **/
    void preloadFromZyppPool();

    /**
     * Look up a package category by name from the cache and return it.
     *
     * If there is no package with that name in the cache, this returns an
     * invalid PkgCategory.
     **/
    PkgCategory category( const QString & pkgName );

    /**
     * Look up a package category by selectable from the cache and return it.
     *
     * If there is no package with that name in the cache, this returns an
     * invalid PkgCategory.
     **/
    PkgCategory category( ZyppSel selectable );
    
    /**
     * Return the number of elements in the cache.
     **/
    int size() const { return (int) _cache.size(); }

    /**
     * Return 'true' if the cache is empty.
     **/
    bool isEmpty() const { return _cache.isEmpty(); }

    /**
     * Clear the content. This is done automatically in the destructor, so a
     * caller should normally not need to call this.
     **/
    void clear();


signals:

    /**
     * Notification about progress while preloading.
     **/
    void progress( int percent );

protected:

    QMap<QString, PkgCategory> _cache;

};  // class PkgCategoryCache

#endif // PkgCategoryCache_h
