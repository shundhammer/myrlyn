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


#ifndef YQPkgDescriptionView_h
#define YQPkgDescriptionView_h


#include <QUrl>
#include <QIcon>

#include "SimpleDesktopParser.h"
#include "YQZypp.h"
#include "YQPkgGenericDetailsView.h"

using std::list;
using std::string;


/**
 * Display the description of a ZyppObj derived object along with its
 * name and summary.
 **/
class YQPkgDescriptionView : public YQPkgGenericDetailsView
{
    Q_OBJECT

public:

    /**
     * Constructor
     **/
    YQPkgDescriptionView( QWidget * parent );

    /**
     * Destructor
     **/
    virtual ~YQPkgDescriptionView();

    /**
     * Show details for the specified package:
     * In this case the package description.
     *
     * Reimplemented from YQPkgGenericDetailsView.
     **/
    virtual void showDetails( ZyppSel selectable ) override;


protected:

    /**
     * Format a multi-line text into paragraphs
     **/
    QString simpleHtmlParagraphs( QString text );

    /**
     * Return HTML code that contains a list of application icons.
     **/
    QString applicationIconList( const list<string> & fileList );

    /**
     * Return HTML code with a base64-encoded icon in an <img> tag.
     **/
    QString base64EncodeIcon( const QIcon & icon ) const;

    /**
     * Find the absolute file name (with path) for an application icon.
     **/
    QString findDesktopIcon ( const QString & iconName ) const;

    /**
     * Search for all desktop files in a file list.
     **/
    QStringList findDesktopFiles( const list<string> & fileList ) const;


    // Data members

    SimpleDesktopParser _desktopParser;
};


#endif // ifndef YQPkgDescriptionView_h
