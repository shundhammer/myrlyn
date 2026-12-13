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
    License:  GPL V2 - See file LICENSE for details.

 */


#ifndef YQPkgGenericDetailsView_h
#define YQPkgGenericDetailsView_h


#include <zypp-core/Date.h>

#include "YQZypp.h"
#include <QTextBrowser>


class QTabWidget;

using std::string;


/**
 * Abstract base class for details views. Handles generic stuff like HTML
 * formatting, Qt slots and display only if this view is visible at all: It may
 * be hidden if it's part of a QTabWidget.
 **/
class YQPkgGenericDetailsView : public QTextBrowser
{
    Q_OBJECT

protected:

    /**
     * Constructor.
     **/
    YQPkgGenericDetailsView( QWidget * parent );

    /**
     * Destructor.
     **/
    virtual ~YQPkgGenericDetailsView();


public:

    /**
     * Return the minimum size required for this widget.
     * Inherited from QWidget.
     **/
    virtual QSize minimumSizeHint() const;

    /**
     * Read a CSS style sheet from a file and return its content in a
     * multi-line string.
     **/
    static QString readStyleSheet( const QString & filename );

    /**
     * Start the html tag and set the CSS style
     */
    static QString htmlStart();

    /**
     * Close the html tag.
     **/
    static QString htmlEnd();

    /**
     * Return a uniform heading in HTML format for the specified selectable:
     * name and summary.
     **/
    static QString htmlHeading( ZyppSel       selectable,
                                Qt::Alignment alignment = Qt::AlignLeft );

    /**
     * Escape characters special to HTML in a (plain text) string, such as:
     * '<'  ->  '&lt;'
     * '>'  ->  '&gt;'
     * '&'  ->  '&amp;'
     *
     * ...and return the escaped string.
     **/
    static QString htmlEscape( const QString & plainText );

    /**
     * Return a string containing a HTML table with 'contents'
     * and the CSS class name 'cssClassName'.
     **/
    static QString table( const QString & contents,
                          const QString & cssClassName = QString() );

    /**
     * Return a string containing a HTML table row with 'contents'.
     **/
    static QString row( const QString & contents );

    /**
     * Return a string containing a HTML table cell with 'contents'.
     **/
    static QString cell( const QString &     contents );
    static QString cell( const std::string & contents );
    static QString cell( int                 contents );
    static QString cell( const zypp::Date &  date     );

    /**
     * Return a string containing a HTML table cell with 'contents'
     * for table headers.
     **/
    static QString hcell( QString contents );


public slots:

    /**
     * Show details for the specified package.
     * Delayed (optimized) display if this is embedded into a QTabWidget
     * parent: In this case, wait until this page becomes visible.
     **/
    void showDetailsIfVisible( ZyppSel selectable );

    // slot clear() inherited from QTextEdit

    /**
     * Show details for the specified package.
     * Reimplement this in derived classes.
     **/
    virtual void showDetails( ZyppSel selectable ) = 0;



protected slots:

    void reloadTab( int newCurrent );

    virtual void reload() { QTextBrowser::reload(); }


protected:

    /**
     * Return a html snippet describing the package categories:
     *   [GUI App]   [KDE6]   [Qt6]
     *   [GUI App]   [Gtk4]
     *   [GUI App]   [Gtk2]   [wxWidgets]   [SDL2]    
     *   (empty)
     *
     * The number of entries in the line is limited by 'maxPkgCategoriesCount'
     * in the '[PkgDetailsViews]' section of the config file
     * (~/.config/openSUSE/Myrlyn.conf). That limit may be 0.
     **/
    QString pkgCategoryLine( ZyppSel selectable ) const;

    /**
     * Read the settings from the config file.
     **/
    void readSettings();

    /**
     * Write the settings back to the config file.
     **/
    void writeSettings();

    /**
     * Return the CSS (HTML Cascading Style Sheet) on this class hierarchy
     * level. The first call reads it from file; all subsequent calls return
     * the cached content.
     **/
    QString cachedStyleSheet();


    // Data members

    QTabWidget * _parentTab;
    ZyppSel      _selectable;
    int          _maxPkgCategoriesCount;
};


#endif // ifndef YQPkgGenericDetailsView_h
