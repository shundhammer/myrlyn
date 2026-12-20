/*  ---------------------------------------------------------
               __  __            _
              |  \/  |_   _ _ __| |_   _ _ __
              | |\/| | | | | '__| | | | | '_ \
              | |  | | |_| | |  | | |_| | | | |
              |_|  |_|\__, |_|  |_|\__, |_| |_|
                      |___/        |___/
    ---------------------------------------------------------

    Project:  Myrlyn Package Manager GUI
    Copyright (c) 2026 Stefan Hundhammer <Stefan.Hundhammer@gmx.de>
    License:  GPL V2 - See file LICENSE for details.

 */


#include <QCoreApplication>
#include <QTreeWidget>
#include <QVBoxLayout>

#include "Exception.h"
#include "Logger.h"
#include "PkgCategoryCache.h"
#include "ProgressDialog.h"
#include "YQPkgRepoList.h"
#include "YQPkgAppFilterView.h"
#include "YQi18n.h"


/**
   Apps / Games tree:

   Apps
     GUI Apps
       Qt / KDE
         KDE
         Pure Qt
       Gtk
       Legacy GUI
         Athena 3D
         Athena
         Tk
       Low-Level Graphics
         SDL
         Cairo
         Vulkan
         OpenGL
         libX11
     TUI Apps (NCurses)
     Desktop Apps
     Other Apps

   Games
     Graphics
       SDL
       Cairo
       Vulkan
       OpenGL
       libX11
     Qt / KDE
       KDE
       Pure Qt
     Gtk
     Text Mode
     Unknown
 **/


// Enum for queries in the above tree to map a tree item in the apps tree above
// to the corresponding selection criteria.
//
// See 'populateAppsTree()' and 'matchesPrimaryFilter()'.

enum AppsTreeQuery
{
    AT_None = 0,

    AT_Apps,
    AT_GuiApps,
    AT_GuiApps_QtKde,
    AT_GuiApps_Kde,
    AT_GuiApps_Qt,
    AT_GuiApps_Gtk,

    AT_GuiApps_Legacy,
    AT_GuiApps_Legacy_Athena3d,
    AT_GuiApps_Legacy_Athena,
    AT_GuiApps_Legacy_Tk,

    AT_GuiApps_LowLevel,
    AT_GuiApps_LowLevel_Sdl,
    AT_GuiApps_LowLevel_Cairo,
    AT_GuiApps_LowLevel_Vulkan,
    AT_GuiApps_LowLevel_OpenGL,
    AT_GuiApps_LowLevel_libX11,

    AT_TuiApps,
    AT_DesktopApps,
    AT_OtherApps,

    AT_LastAppsQuery,  // Marker

    AT_Games,
    AT_Games_Graphics,
    AT_Games_Graphics_Sdl,
    AT_Games_Graphics_Cairo,
    AT_Games_Graphics_Vulkan,
    AT_Games_Graphics_OpenGL,
    AT_Games_Graphics_libX11,

    AT_Games_QtKde,
    AT_Games_Kde,
    AT_Games_Qt,
    AT_Games_Gtk,

    AT_Games_TextMode,
    AT_Games_Unknown
};


// Enum for the columns
enum AppsTreeCol
{
    NameCol = 0
};


/**
 * Item type for a QTreeWidget for an apps tree.
 **/
class AppsTreeItem: public QTreeWidgetItem
{
public:

    /**
     * Constructor for a toplevel item.
     **/
    AppsTreeItem( QTreeWidget *   parentTree,
                  const QString & name,
                  AppsTreeQuery   appsTreeQuery ):
        QTreeWidgetItem( parentTree ),
        _appsTreeQuery( appsTreeQuery )
        {
            init( name );
        }

    /**
     * Constructor for a sub-item.
     **/
    AppsTreeItem( AppsTreeItem *  parentItem,
                  const QString & name,
                  AppsTreeQuery   appsTreeQuery ):
        QTreeWidgetItem( parentItem ),
        _appsTreeQuery( appsTreeQuery )
        {
            init( name );
        }

    AppsTreeQuery appsTreeQuery() const { return _appsTreeQuery; }


protected:

    void init( const QString & name )
        {
            setText( NameCol, name );
            setExpanded( true );
        }

    AppsTreeQuery _appsTreeQuery;
};




YQPkgAppFilterView::YQPkgAppFilterView( QWidget * parent ):
    YQPkgSecondaryFilterView( parent ),
    _primaryFilterPane( 0 ),
    _outerLayout( 0 ),
    _initialTreeSelection( 0 ),
    _cacheProgressDialog( 0 )
{
    layoutPrimaryFilter();
    layoutSplitter( _primaryFilterPane );

    connect ( &_pkgCategoryCache, SIGNAL( progress            ( int ) ),
              this,               SLOT  ( preloadCacheProgress( int ) ) );

    connect( _appsTree, SIGNAL( itemSelectionChanged() ),
	     this,      SLOT  ( filter()               ) );

    if ( _initialTreeSelection )
        _appsTree->setCurrentItem( _initialTreeSelection );
}


YQPkgAppFilterView::~YQPkgAppFilterView()
{
    if ( _cacheProgressDialog )
        delete _cacheProgressDialog;
}


void
YQPkgAppFilterView::layoutPrimaryFilter()
{
    _primaryFilterPane = new QWidget( this );
    CHECK_NEW( _primaryFilterPane );

    _outerLayout = new QVBoxLayout( _primaryFilterPane );
    CHECK_NEW( _outerLayout );
    _outerLayout->setContentsMargins( 0, 0, 0, 0 ); // left / top / right / bottom

    _appsTree = createAppsTree( this );
    _outerLayout->addWidget( _appsTree );
    populateAppsTree();
}


QTreeWidget *
YQPkgAppFilterView::createAppsTree( QWidget * parent )
{
    QTreeWidget * tree = new QTreeWidget( parent );
    CHECK_NEW( tree );

    tree->setHeaderLabels( QStringList() << _( "Name" ) );
    tree->setHeaderHidden( true );
    tree->setSortingEnabled( false );

    return tree;
}


void
YQPkgAppFilterView::addSecondaryFilters()
{
    addAllPackagesFilter();
    addInstalledPackagesFilter();
    addNotInstalledPackagesFilter();
    addSearchFilterView();
}

void
YQPkgAppFilterView::lazyInit()
{
    preloadPkgCategoryCache();
}


void
YQPkgAppFilterView::preloadPkgCategoryCache()
{
    _cacheProgressDialog = new ProgressDialog( _( "Analyzing Packages..." ) );
    CHECK_PTR( _cacheProgressDialog );

    _pkgCategoryCache.preloadFromZyppPool();

    delete _cacheProgressDialog;
    _cacheProgressDialog = 0;
}


void
YQPkgAppFilterView::preloadCacheProgress( int percent )
{
    if ( ! _cacheProgressDialog )
        return;

    const int millisec   = 300;
    bool doProcessEvents = _cacheProgressDialog->showDelayed( millisec );

    if ( percent > _cacheProgressDialog->value() )
    {
        _cacheProgressDialog->setValue( percent );
        doProcessEvents = true;
    }

    if ( doProcessEvents )
    {
        QCoreApplication::processEvents( QEventLoop::AllEvents,
                                         500 ); //millisec
    }
}


AppsTreeItem *
YQPkgAppFilterView::selectedTreeItem() const
{
    QTreeWidgetItem * item = _appsTree->currentItem();

    if ( ! item )
	return 0;

    return dynamic_cast<AppsTreeItem *> (item);
}


void
YQPkgAppFilterView::primaryFilter()
{
    AppsTreeItem * item = selectedTreeItem();

    if ( ! item )
        return;

    emit filterStart();
    int query = item->appsTreeQuery();
    int count = 0;

    for ( ZyppPoolIterator it = zyppPkgBegin();
          it != zyppPkgEnd();
          ++it )
    {
        ZyppSel sel = *it;

        if ( matchesPrimaryFilter( query, sel ) )
        {
            emit primaryFilterMatch( sel, tryCastToZyppPkg( sel->theObj() ) );
            count++;
        }
    }

    logDebug() << "Query for \"" << itemPath( item ) << "\": "
               << count << " results" << endl;

    emit filterFinished();
}


QString
YQPkgAppFilterView::itemPath( QTreeWidgetItem * item ) const
{
    QStringList parents;

    while ( item )
    {
        parents << item->text( NameCol );
        item = item->parent();
    }

    QStringList path;

    for ( QStringList::reverse_iterator it = parents.rbegin();
          it != parents.rend();
          ++it )
    {
        path << *it;
    }

    return path.join( " -> " );
}


void
YQPkgAppFilterView::populateAppsTree()
{
    CHECK_PTR( _appsTree );

    AppsTreeItem * appsItem    = new AppsTreeItem( _appsTree,   _( "Apps"     ), AT_Apps          );
    AppsTreeItem * guiAppsItem = new AppsTreeItem( appsItem,    _( "GUI Apps" ), AT_GuiApps       );
    AppsTreeItem * qtKdeItem   = new AppsTreeItem( guiAppsItem, _( "Qt / KDE" ), AT_GuiApps_QtKde );
    new AppsTreeItem( qtKdeItem,   _( "KDE"      ), AT_GuiApps_Kde );
    new AppsTreeItem( qtKdeItem,   _( "Pure Qt"  ), AT_GuiApps_Qt  );
    new AppsTreeItem( guiAppsItem, _( "Gtk"      ), AT_GuiApps_Gtk );

    AppsTreeItem * legacyItem   = new AppsTreeItem( guiAppsItem, _( "Legacy GUI" ), AT_GuiApps_Legacy );
    new AppsTreeItem( legacyItem,  _( "Athena 3D" ), AT_GuiApps_Legacy_Athena3d );
    new AppsTreeItem( legacyItem,  _( "Athena"    ), AT_GuiApps_Legacy_Athena   );
    new AppsTreeItem( legacyItem,  _( "Tk"        ), AT_GuiApps_Legacy_Tk       );

    AppsTreeItem * lowLevelItem = new AppsTreeItem( guiAppsItem, _( "Low-Level Graphics" ), AT_GuiApps_LowLevel );
    new AppsTreeItem( lowLevelItem, _( "SDL"    ), AT_GuiApps_LowLevel_Sdl    );
    new AppsTreeItem( lowLevelItem, _( "Cairo"  ), AT_GuiApps_LowLevel_Cairo  );
    new AppsTreeItem( lowLevelItem, _( "Vulkan" ), AT_GuiApps_LowLevel_Vulkan );
    new AppsTreeItem( lowLevelItem, _( "OpenGL" ), AT_GuiApps_LowLevel_OpenGL );
    new AppsTreeItem( lowLevelItem, _( "libX11" ), AT_GuiApps_LowLevel_libX11 );

    new AppsTreeItem( appsItem, _( "TUI Apps (NCurses)" ), AT_TuiApps );
    new AppsTreeItem( appsItem, _( "Desktop Apps"       ), AT_DesktopApps );
    new AppsTreeItem( appsItem, _( "Other Apps"         ), AT_OtherApps );

    AppsTreeItem * gamesItem         = new AppsTreeItem( _appsTree, _( "Games" ),    AT_Games          );
    AppsTreeItem * graphicsGamesItem = new AppsTreeItem( gamesItem, _( "Graphics" ), AT_Games_Graphics );
    new AppsTreeItem( graphicsGamesItem, _( "SDL"    ), AT_Games_Graphics_Sdl    );
    new AppsTreeItem( graphicsGamesItem, _( "Cairo"  ), AT_Games_Graphics_Cairo  );
    new AppsTreeItem( graphicsGamesItem, _( "Vulkan" ), AT_Games_Graphics_Vulkan );
    new AppsTreeItem( graphicsGamesItem, _( "OpenGL" ), AT_Games_Graphics_OpenGL );
    new AppsTreeItem( graphicsGamesItem, _( "libX11" ), AT_Games_Graphics_libX11 );

    AppsTreeItem * qtKdeGamesItem   = new AppsTreeItem( gamesItem, _( "Qt / KDE" ), AT_Games_QtKde );
    new AppsTreeItem( qtKdeGamesItem,   _( "KDE"      ), AT_Games_Kde );
    new AppsTreeItem( qtKdeGamesItem,   _( "Pure Qt"  ), AT_Games_Qt  );
    new AppsTreeItem( gamesItem,        _( "Gtk"      ), AT_Games_Gtk );

    new AppsTreeItem( gamesItem, _( "Text Mode" ), AT_Games_TextMode );
    new AppsTreeItem( gamesItem, _( "Unknown"   ), AT_Games_Unknown  );

    _initialTreeSelection = guiAppsItem;
}


bool
YQPkgAppFilterView::matchesPrimaryFilter( int query, ZyppSel sel )
{
    if ( sel->status() == S_Taboo )
        return false;

    PkgCategory cat = _pkgCategoryCache.category( sel );

    // Save a lot of additional checks down in the large 'switch()' by checking
    // the broad type (app or game) first and return immediately if it doesn't
    // fit already.

    if ( query >= AT_Apps && query < AT_LastAppsQuery )
    {
        if ( cat.isGame() )
            return false;

        if ( ! cat.isApp() )
            return false;
    }
    else if ( query >= AT_Games )
    {
        if ( ! cat.isGame() )
            return false;
    }

    //
    // Details check
    //

    switch ( (AppsTreeQuery) query )
    {
        case AT_None:           return false;

            // cat.isApp() && ! cat.isGame() are already checked at this point.

        case AT_Apps:           return cat.isApp();
        case AT_GuiApps:        return cat.isGuiApp();
        case AT_GuiApps_QtKde:  return cat.usesQt() || cat.usesKde();
        case AT_GuiApps_Kde:    return cat.usesKde();
        case AT_GuiApps_Qt:     return cat.usesQt() && ! cat.usesKde() && ! cat.usesGtk();
        case AT_GuiApps_Gtk:    return cat.usesGtk();

        case AT_GuiApps_Legacy:  return ( cat.usesAthena3d() ||
                                          cat.usesAthena()   ||
                                          cat.usesTk()          );

        case AT_GuiApps_Legacy_Athena3d:  return cat.usesAthena3d();
        case AT_GuiApps_Legacy_Athena:    return cat.usesAthena();
        case AT_GuiApps_Legacy_Tk:        return cat.usesTk();

        case AT_GuiApps_LowLevel:         return cat.usesLowLevelGraphics();
        case AT_GuiApps_LowLevel_Sdl:     return cat.usesSdl();
        case AT_GuiApps_LowLevel_Cairo:   return cat.usesCairo();
        case AT_GuiApps_LowLevel_Vulkan:  return cat.usesVulkan();
        case AT_GuiApps_LowLevel_OpenGL:  return cat.usesOpenGl();
        case AT_GuiApps_LowLevel_libX11:  return cat.usesX11Only();

        case AT_TuiApps:        return cat.isTuiApp();
        case AT_DesktopApps:    return cat.isDesktopApp() && ( ! cat.isGuiApp() &&
                                                               ! cat.isTuiApp()    );

        case AT_OtherApps:      return cat.isApp() && ( ! cat.isDesktopApp() &&
                                                        ! cat.isGuiApp()     &&
                                                        ! cat.isTuiApp()        );

        case AT_LastAppsQuery:  return false; // Just to handle all cases so g++ doesn't complain

            // ----------------------------------------------------------------------
            // cat.isGame() is already checked at this point.
            // Note that cat.isApp() can be true for a game if it has a 'provides: application()'.
            // This is not a problem.

        case AT_Games:                  return true;
        case AT_Games_Graphics:         return cat.isGraphicsGame();
        case AT_Games_Graphics_Sdl:     return cat.usesSdl();
        case AT_Games_Graphics_Cairo:   return cat.usesCairo();
        case AT_Games_Graphics_Vulkan:  return cat.usesVulkan();
        case AT_Games_Graphics_OpenGL:  return cat.usesOpenGl();
        case AT_Games_Graphics_libX11:  return cat.usesX11Only();

        case AT_Games_QtKde:            return cat.usesQt() || cat.usesKde();
        case AT_Games_Kde:              return cat.usesKde();
        case AT_Games_Qt:               return cat.usesQt() && ! cat.usesKde() && ! cat.usesGtk();
        case AT_Games_Gtk:              return cat.usesGtk();

        case AT_Games_TextMode:         return cat.isTextModeGame();
        case AT_Games_Unknown:          return ! cat.isGraphicsGame() && ! cat.isTextModeGame();

            // Note: Using extra round brackets in some places
            // to avoid Emacs using a weird auto-indentation.

            // no 'default' branch so the compiler can catch unhandled enum values.
    }

    return false;
}


