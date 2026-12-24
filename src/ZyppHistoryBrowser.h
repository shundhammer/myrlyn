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


#ifndef ZyppHistoryBrowser_h
#define ZyppHistoryBrowser_h

#include <QDialog>
#include <QPointer>
#include "ZyppHistoryEvents.h"


// Generated with 'uic' from a Qt designer .ui form: zypp-history-browser.ui
//
// Check out ../build/src/myrlyn_autogen/include/ui_zypp-history-browser.h
// for the variable names of the widgets.

#include "ui_zypp-history-browser.h"


class QTreeWidgetItem;
class ZyppHistoryFilterDialog;
class ZyppHistoryFilter;


/**
 * Dialog to browser the zypp history.
 **/
class ZyppHistoryBrowser: public QDialog
{
    Q_OBJECT

public:

    /**
     * Constructor
     **/
    ZyppHistoryBrowser( QWidget * parent = 0 );

    /**
     * Destructor
     **/
    virtual ~ZyppHistoryBrowser();

    /**
     * Create a shared instance of this class (if it doesn't exist yet) and
     * open it. This may throw exceptions.
     * The window will delete itself when closed.
     **/
    static void openSharedInstance();

    /**
     * Close and delete the shared instance of this class.
     **/
    static void closeSharedInstance();


protected slots:

    /**
     * Notification that the user clicked on an item in the timeline
     * (navigation) tree.
     **/
    void timeLineClicked( QTreeWidgetItem * item );

    /**
     * Populate the events tree with the same content as before,
     * but possibly different settings.
     **/
    void populateEventsTree();

    void openFilterDialog();

    void clearFilter();


protected:

    void connectWidgets();
    void populate();
    void populateTimeLineTree();
    void selectLastTimeLineItem();
    void setColWidths();
    void updateCurrentFilterLabel();

    /**
     * Populate the events tree with events that match the given date.
     **/
    void populateEventsTree( const QString & date );

    /**
     * Return a list of unique dates of the timestamps of the toplevel (usually
     * command) zypp history events.
     **/
    QStringList uniqueDates();

    /**
     * Return the number of days in the given month (1..12) of the specified
     * year.
     **/
    int  daysInMonth( int year, int month ) const;

    /**
     * Return 'true' if any item in 'stringList' starts with 'searchText',
     * 'false' otherwise.
     **/
    bool anyItemstartsWith( const QString     & searchText,
                            const QStringList & stringList ) const;

    /**
     * Create a QTreeWidgetItem for the given zypp history event and add it as
     * a child item to 'parentItem' if specified, or as a toplevel item to the
     * event tree widget.
     *
     * Events that have child events (like CommandEvent) will call this
     * recursively.
     **/
    void addEventItem( ZyppHistoryEvents::Event * event,
                       QTreeWidgetItem          * parentItem = 0 );


    void fillCommandItem( QTreeWidgetItem * item, ZyppHistoryEvents::Event * event );
    void fillPkgItem    ( QTreeWidgetItem * item, ZyppHistoryEvents::Event * event );
    void fillRepoItem   ( QTreeWidgetItem * item, ZyppHistoryEvents::Event * event );
    void fillPatchItem  ( QTreeWidgetItem * item, ZyppHistoryEvents::Event * event );

    /**
     * Return the zypp history events, possibly with any filters applied.
     **/
    ZyppHistoryEvents::EventList events();

    /**
     * Filter all events
     **/
    void filterEvents();

    /**
     * Filter one event. Return 'true' to keep this event, 'false' if not.
     **/
    bool filterEvent( ZyppHistoryEvents::Event * event );

    /**
     * Set a new ZyppHistoryFilter and delete the old one if non-null.
     **/
    void setFilter( ZyppHistoryFilter * filter );

    void readSettings();
    void writeSettings();


    // Data members

    Ui::ZyppHistoryBrowser *     _ui;  // see ui_zypp-history-browser.h
    QTreeWidgetItem        *     _lastTimeLineItem;
    int                          _trivialPkgInstallCount;
    int                          _trivialPkgRemoveCount;

    ZyppHistoryEvents::EventList _filteredEvents;
    bool                         _filteredEventsDirty;
    ZyppHistoryFilterDialog *    _filterDialog;
    ZyppHistoryFilter       *    _filter;

    static QPointer<ZyppHistoryBrowser> _sharedInstance;
};


#endif // ZyppHistoryBrowser_h
