/*  ---------------------------------------------------------
               __  __            _
              |  \/  |_   _ _ __| |_   _ _ __
              | |\/| | | | | '__| | | | | '_ \
              | |  | | |_| | |  | | |_| | | | |
              |_|  |_|\__, |_|  |_|\__, |_| |_|
                      |___/        |___/
    ---------------------------------------------------------

    Project:  Myrlyn Package Manager GUI
    Copyright (c) 2024-25 SUSE LLC
              (c) 2026 Stefan.Hundhammer@gmx.de
    License:  GPL V2 - See file LICENSE for details.

 */


#include <QVBoxLayout>
#include <QSplitter>

#include "Exception.h"
#include "Logger.h"
#include "YQPkgSearchFilterView.h"
#include "YQPkgStatusFilterView.h"
#include "YQi18n.h"
#include "YQPkgSecondaryFilterView.h"

#ifndef VERBOSE_FILTER_VIEWS
#  define VERBOSE_FILTER_VIEWS  0
#endif


YQPkgSecondaryFilterView::YQPkgSecondaryFilterView( QWidget * parent ):
    QWidget( parent ),
    _lazyInitDone( false ),
    _allPackages(0),
    _installedPackages(0),
    _notInstalledPackages(0),
    _searchFilterView(0),
    _statusFilterView(0)
{
}


YQPkgSecondaryFilterView::~YQPkgSecondaryFilterView()
{
    // NOP
}


void YQPkgSecondaryFilterView::layoutSplitter( QWidget * primaryWidget )
{
    QVBoxLayout * layout = new QVBoxLayout( this );
    CHECK_NEW( layout );
    layout->setContentsMargins( 0, 0, 0, 0);

    QSplitter * splitter = new QSplitter( Qt::Vertical, this );
    CHECK_NEW( splitter );

    layout->addWidget( splitter );
    splitter->addWidget( primaryWidget );

    QSizePolicy sizePolicy( QSizePolicy::Ignored,             // hor
                            QSizePolicy::MinimumExpanding );  // vert
    sizePolicy.setHorizontalStretch( 0 );
    sizePolicy.setVerticalStretch( 100 );
    primaryWidget->setSizePolicy( sizePolicy );

    layoutSecondaryFilters( splitter );
}


QWidget *
YQPkgSecondaryFilterView::layoutSecondaryFilters( QWidget * parent )
{
    QWidget * _secondaryFiltersPane = new QWidget( parent );
    CHECK_NEW( _secondaryFiltersPane );

    QVBoxLayout * layout = new QVBoxLayout();
    CHECK_NEW( layout );

    _secondaryFiltersPane->setLayout( layout );
    layout->setContentsMargins( 0, 15, 0, 0 ); // left / top / right / bottom

    // Translators: This is a combo box where the user can apply a secondary filter
    // in addition to the primary filter by repository.

    _secondaryFiltersCombo = new QY2ComboTabWidget( _( "&Secondary Filter:" ));
    CHECK_NEW( _secondaryFiltersCombo );
    layout->addWidget( _secondaryFiltersCombo );
    addSecondaryFilters();

    connect( _secondaryFiltersCombo, SIGNAL( currentChanged( QWidget * ) ),
             this,                   SLOT  ( filter()                    ) );

    return _secondaryFiltersCombo;
}


void
YQPkgSecondaryFilterView::addSecondaryFilters()
{
    addAllPackagesFilter();
    addInstalledPackagesFilter();
    addNotInstalledPackagesFilter();
    addSearchFilterView();
    addStatusFilterView();
}


QWidget *
YQPkgSecondaryFilterView::addAllPackagesFilter()
{
    _allPackages = new QWidget( this );
    CHECK_NEW( _allPackages );
    _secondaryFiltersCombo->addEmptyPage( _( "All Packages" ), _allPackages );

    return _allPackages;
}


QWidget *
YQPkgSecondaryFilterView::addInstalledPackagesFilter()
{
    _installedPackages = new QWidget( this );
    CHECK_NEW( _installedPackages );
    _secondaryFiltersCombo->addEmptyPage( _( "Installed Packages" ), _installedPackages );

    return _installedPackages;
}


QWidget *
YQPkgSecondaryFilterView::addNotInstalledPackagesFilter()
{
    _notInstalledPackages = new QWidget( this );
    CHECK_NEW( _notInstalledPackages );
    _secondaryFiltersCombo->addEmptyPage( _( "Not Installed Packages" ), _notInstalledPackages );

    return _notInstalledPackages;
}


QWidget *
YQPkgSecondaryFilterView::addSearchFilterView()
{
    //
    // Package search view
    // (only with the basic search fields to save some screen space)
    //

    _searchFilterView = new YQPkgSearchFilterView( this, YQPkgSearchFilterView::BasicSearchFields );
    CHECK_NEW( _searchFilterView );
    _secondaryFiltersCombo->addPage( _( "Search" ), _searchFilterView );

    connect( _searchFilterView, SIGNAL( filterStart() ),
             this,              SLOT  ( filter()      ) );

    return _searchFilterView;
}


QWidget *
YQPkgSecondaryFilterView::addStatusFilterView()
{
    _statusFilterView = new YQPkgStatusFilterView( this );
    CHECK_NEW( _statusFilterView );

    _secondaryFiltersCombo->addPage( _( "Status" ), _statusFilterView );

    connect( _statusFilterView, SIGNAL( filterStart() ),
             this,              SLOT  ( filter()      ) );

    return _statusFilterView;
}


void
YQPkgSecondaryFilterView::connectFilter( QWidget * filterWidget )
{
    // Directly propagate signals filterStart() and filterFinished()
    // from the primary filter to the outside

    connect( filterWidget, SIGNAL( filterStart() ),
             this,         SIGNAL( filterStart() ) );

    connect( filterWidget, SIGNAL( filterFinished() ),
             this,         SIGNAL( filterFinished() ) );

    connectSecondaryFilters( filterWidget );
}


void
YQPkgSecondaryFilterView::connectSecondaryFilters( QWidget * filterWidget )
{
    // Redirect filterMatch() and filterNearMatch() signals to the secondary filter

    connect( filterWidget, SIGNAL( filterMatch             ( ZyppSel, ZyppPkg ) ),
             this,         SLOT  ( primaryFilterMatch      ( ZyppSel, ZyppPkg ) ) );

    connect( filterWidget, SIGNAL( filterNearMatch         ( ZyppSel, ZyppPkg ) ),
             this,         SLOT  ( primaryFilterNearMatch  ( ZyppSel, ZyppPkg ) ) );
}


void
YQPkgSecondaryFilterView::showFilter( QWidget * newFilter )
{
    if ( newFilter == this )
    {
        if ( ! _lazyInitDone )
        {
            lazyInit();
            _lazyInitDone = true;
        }

        filter();
    }
}


void
YQPkgSecondaryFilterView::filter()
{
#if VERBOSE_FILTER_VIEWS
    logVerbose() << metaObject()->className() << ": Filtering" << endl;
#endif

    primaryFilter();
}


void
YQPkgSecondaryFilterView::primaryFilterMatch( ZyppSel selectable,
                                              ZyppPkg pkg )
{
    if ( secondaryFilterMatch( selectable, pkg ) )
        emit filterMatch( selectable, pkg );
}


void
YQPkgSecondaryFilterView::primaryFilterNearMatch( ZyppSel  selectable,
                                                  ZyppPkg  pkg )
{
    if ( secondaryFilterMatch( selectable, pkg ) )
        emit filterNearMatch( selectable, pkg );
}


bool
YQPkgSecondaryFilterView::secondaryFilterMatch( ZyppSel selectable,
                                                ZyppPkg pkg )
{
    QWidget * page = currentPage();

    if ( page == 0 )
        return true;

    if ( page == _allPackages )
    {
        return true;
    }
    else if ( page == _installedPackages )
    {
        return ( isInstalled( selectable ) );
    }
    else if ( page == _notInstalledPackages )
    {
        return ( ! isInstalled( selectable ) );
    }
    else if ( page == _searchFilterView )
    {
        return _searchFilterView->check( selectable, pkg );
    }
    else if ( page == _statusFilterView )
    {
        return _statusFilterView->check( selectable, pkg );
    }

    return true;
}


bool
YQPkgSecondaryFilterView::isInstalled( ZyppSel selectable ) const
{
    switch ( selectable->status() )
    {
        case S_KeepInstalled:
        case S_Protected:

        case S_Install:
        case S_Update:
        case S_Del:

        case S_AutoInstall:
        case S_AutoUpdate:
        case S_AutoDel:
            return true;

        case S_NoInst:
        case S_Taboo:
            return false;

            // No 'default' branch to let the compiler catch
            // unhandled enum values
    }

    /*NOTREACHED*/
    return false;
}
