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
#include <QPushButton>
#include <QVBoxLayout>

#include "Exception.h"
#include "Logger.h"
#include "PkgCategoryCache.h"
#include "ProgressDialog.h"
#include "YQPkgRepoList.h"
#include "YQPkgAppFilterView.h"
#include "YQi18n.h"


YQPkgAppFilterView::YQPkgAppFilterView( QWidget * parent )
    : YQPkgSecondaryFilterView( parent )
    , _primaryFilterPane( 0 )
    , _outerLayout( 0 )
    , _cacheProgressDialog( 0 )
{
    layoutPrimaryFilter();
    layoutSplitter( _primaryFilterPane );

    connect ( &_pkgCategoryCache, SIGNAL( progress            ( int ) ),
              this,               SLOT  ( preloadCacheProgress( int ) ) );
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

    QPushButton * button = new QPushButton( "Click Me", this );
    CHECK_NEW( button );

    _outerLayout->addStretch( 1 );
    _outerLayout->addWidget( button );
    _outerLayout->addStretch( 1 );

    connect( button, SIGNAL( clicked()     ),
             this,   SLOT  ( doSomething() ) );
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


void
YQPkgAppFilterView::primaryFilter()
{
    emit filterStart();
    int count = 0;

    for ( ZyppPoolIterator it = zyppPkgBegin();
          it != zyppPkgEnd();
          ++it )
    {
        ZyppSel sel = *it;

        if ( matchesPrimaryFilter( sel ) )
        {
            emit primaryFilterMatch( sel, tryCastToZyppPkg( sel->theObj() ) );
            count++;
        }
    }

    logDebug() << count << " results" << endl;

    emit filterFinished();
}


bool
YQPkgAppFilterView::matchesPrimaryFilter( ZyppSel sel )
{
    if ( sel->status() == S_Taboo )
        return false;

    PkgCategory pkgCategory = _pkgCategoryCache.category( sel );

    if ( pkgCategory.isApp() || pkgCategory.isGame() )
        return true;

    return false;
}


void YQPkgAppFilterView::doSomething()
{
    logInfo() << endl;
}

