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


#ifndef YQPkgAppFilterView_h
#define YQPkgAppFilterView_h


#include "YQPkgSecondaryFilterView.h"
#include "PkgCategoryCache.h"


class QLayout;
class QPushButton;
class QTreeWidget;
class QWidget;
class QWidgetItem;
class ProgressDialog;
class AppsTreeItem;


class YQPkgAppFilterView : public YQPkgSecondaryFilterView
{
    Q_OBJECT

public:

    /**
     * Constructor
     **/
    YQPkgAppFilterView( QWidget * parent );

    /**
     * Destructor
     **/
    virtual ~YQPkgAppFilterView();


protected slots:

    /**
     * Show progress while updating the package category cache.
     **/
    void preloadCacheProgress( int percent );


protected:

    /**
     * Lazy init the first time showFilter() is called.
     * Reimplemented from YQPkgSecondaryFilterView.
     **/
    virtual void lazyInit() override;

    /**
     * Create the widgets for the primary filter pane.
     **/
    void layoutPrimaryFilter();

    /**
     * Create the apps tree widget to select a query.
     **/
    QTreeWidget * createAppsTree( QWidget * parent );

    /**
     * Fill the apps tree widget with items.
     **/
    void populateAppsTree();

    /**
     * Add the secondary filters.
     * Reimplemented from YQPkgSecondaryFilterView.
     **/
    virtual void addSecondaryFilters() override;

    /**
     * Preload the package category cache from the zypp pool and show a
     * progress dialog if this takes longer than a few seconds.
     **/
    void preloadPkgCategoryCache();

    /**
     * The actual filter method: Iterate over the pool and find the packages
     * that belong to this repo.
     **/
    virtual void primaryFilter();

    /**
     * Return 'true' if 'sel' matches the primary filter, 'false' if not.
     **/
    bool matchesPrimaryFilter( int rawQuery, ZyppSel sel );

    /**
     * Return the currently selected item in the apps tree or 0 if nothing is
     * selected.
     **/
    AppsTreeItem * selectedTreeItem() const;

    /**
     * Return the item's path from top to bottom.
     **/
    QString itemPath( QTreeWidgetItem * item ) const;


    // Data members

    QWidget          * _primaryFilterPane;
    QVBoxLayout      * _outerLayout;
    QTreeWidget      * _appsTree;
    QTreeWidgetItem  * _initialTreeSelection;
    ProgressDialog   * _cacheProgressDialog;

    PkgCategoryCache   _pkgCategoryCache;
};


#endif // ifndef YQPkgAppFilterView_h
