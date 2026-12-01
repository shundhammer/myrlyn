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

#include <zypp/Package.h>
#include <zypp/PoolItem.h>
#include <zypp/ui/Selectable.h>

#include "Logger.h"
#include "YQi18n.h"
#include "utf8.h"
#include "YQPkgChangeLogView.h"

#define SHORT_TIMESTAMP  1

static const int MaxChangeLogEntries = 512;


YQPkgChangeLogView::YQPkgChangeLogView( QWidget * parent )
    : YQPkgGenericDetailsView( parent )
{
}


YQPkgChangeLogView::~YQPkgChangeLogView()
{
    // NOP
}


void
YQPkgChangeLogView::showDetails( ZyppSel selectable )
{
    _selectable = selectable;

    if ( ! selectable )
    {
	clear();
	return;
    }

    // logVerbose() << "Generating changelog..." << endl;

    QString html = htmlStart();
    html += htmlHeading( selectable, Qt::AlignCenter );

    ZyppPkg installed = tryCastToZyppPkg( selectable->installedObj() );

    if ( installed )
    {
        html += changeLogTable( installed->changelog() );

        int omittedCount = installed->changelog().size() - MaxChangeLogEntries;

        if ( omittedCount > 0)
        {
            html.append( "<p class='note'>"
                         + omittedEntries( omittedCount, installed->name() )
                         + "</p>" );
        }
    }
    else
    {
	html += "<p><i>" + _( "Information only available for installed packages." ) + "</i></p>";
    }

    html += htmlEnd();
    setHtml( html );
}



QString
YQPkgChangeLogView::changeLogTable( const zypp::Changelog & changeLog ) const
{
    // logVerbose () << "Changelog size: " << changeLog.size() << " entries" << endl;

    QString html;
    int count = 0;

    for ( const zypp::ChangelogEntry & entry: changeLog )
    {
        QString timestamp  = humanReadableTimestamp( entry.date() );
        QString author     = htmlEscape( fromUTF8( entry.author() ) );
        QString spacing    = QString( "&nbsp;" ).repeated( 3 );

        html += entryHeaderCell( "<b>" +  timestamp + "</b>" + spacing + author );

	QString changes = htmlEscape( fromUTF8( entry.text() ) );
	changes.replace( "\n", "<br>"  );
	changes.replace( " ", "&nbsp;" );

	html += entryContentCell( changes );

        if ( ++count == MaxChangeLogEntries )
            break;
    }

    return html.isEmpty() ? "" : table( html, "changelog" );
}


QString
YQPkgChangeLogView::humanReadableTimestamp( zypp::Date date ) const
{
    // Change the insane ultra-unreadable US date format like
    // "Thu 20 Mar 2025 01:00:00 PM CET" (WTF?!) into a human-readable
    // format like ISO date (YYYY-mm-dd): "2025-03-20".
    //
    // I had to put up with those medieval US measurements for way too many
    // decades. Enough.
    //
    // Also, who needs the time in a change log, and worse, with seconds?
    // Who cares what timezone this was in?
    // Who cares about the weekday?
    // All this garbage just distracts from the content.
    //
    // -- HuHa 2026-12-01

#if SHORT_TIMESTAMP
    QString timestamp = fromUTF8( date.form( "%F" ) ); // see 'man strftime'
#else
    QString timestamp = fromUTF8( date.form( "%F  %H:%m %Z (UTC%z)" ) ); // see 'man strftime'
#endif

    return timestamp;
}


QString
YQPkgChangeLogView::entryHeaderCell( const QString & content ) const
{
    QString html;

    html  = "<td valign='top' class='entry-header'>";
    html += content + "</td>";

    html = "<tr>" + html + "</tr>";

    return html;
}


QString
YQPkgChangeLogView::entryContentCell( const QString & content ) const
{
    QString html;

    html  = "<td valign='top' class='entry-content'>";
    html += content + "</td>";

    html = "<tr>" + html + "</tr>";

    return html;
}


QString
YQPkgChangeLogView::omittedEntries( int                 omittedCount,
                                    const std::string & pkgName )
{
    QString rpmCmd = QString( "rpm -q --changelog %1" ).arg( fromUTF8( pkgName ) );

    QString msg = _( "(%1 more; run \"%2\" to see the complete change log)" )
        .arg( omittedCount )
        .arg( rpmCmd );

    return msg;
}

