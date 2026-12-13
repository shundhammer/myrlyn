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


#include <QSettings>
#include <QTabWidget>
#include <QFile>

#include <zypp/Edition.h>
#include <zypp/PoolItem.h>
#include <zypp/ResObject.h>
#include <zypp/ui/Selectable.h>

#include "Exception.h"
#include "Logger.h"
#include "PkgCategory.h"
#include "utf8.h"
#include "YQPkgGenericDetailsView.h"

#ifndef VERBOSE_DETAILS_VIEWS
#  define VERBOSE_DETAILS_VIEWS  0
#endif


YQPkgGenericDetailsView::YQPkgGenericDetailsView( QWidget * parent ):
    QTextBrowser( parent ),
    _maxPkgCategoriesCount( 999 )
{
    _selectable = 0;

    readSettings();
    document()->setDefaultStyleSheet( cachedStyleSheet() );
    setOpenLinks( false ); // Don't clear document when a link is clicked
    setFrameStyle( QFrame::NoFrame );
    _parentTab  = dynamic_cast<QTabWidget *>( parent );

    if ( _parentTab )
    {
        connect( _parentTab, SIGNAL( currentChanged( int ) ),
                 this,       SLOT  ( reloadTab     ( int ) ) );
    }
}


YQPkgGenericDetailsView::~YQPkgGenericDetailsView()
{
    writeSettings();
}


QString
YQPkgGenericDetailsView::cachedStyleSheet()
{
    static QString styleSheet = readStyleSheet( ":/css/details-views.css" );

    return styleSheet;
}


QString
YQPkgGenericDetailsView::readStyleSheet( const QString & filename )
{
    QFile file( filename );

    if ( ! file.open( QIODevice::ReadOnly | QIODevice::Text ) )
    {
        QString msg = QString( "Can't read style sheet %1" ).arg( filename );
        THROW( FileException( filename, msg ) );
    }

    QTextStream stream( &file );
    QString content = stream.readAll();

    return content;
}


void
YQPkgGenericDetailsView::reloadTab( int newCurrent )
{
    if ( _parentTab && _parentTab->widget( newCurrent ) == this )
    {
        showDetailsIfVisible( _selectable );
    }
}


void
YQPkgGenericDetailsView::showDetailsIfVisible( ZyppSel selectable )
{
    _selectable = selectable;

    if ( _parentTab )  // Is this view embedded into a tab widget?
    {
        if ( _parentTab->currentWidget() == this )  // Is this page the topmost?
        {
#if VERBOSE_DETAILS_VIEWS

            logVerbose() << metaObject()->className() << ": Showing "
                         << ( selectable ? selectable->name() : "NULL" )
                         << endl;
#endif
            showDetails( selectable );
        }
    }
    else  // No tab parent - simply show data unconditionally.
    {
        showDetails( selectable );
    }
}


QSize
YQPkgGenericDetailsView::minimumSizeHint() const
{
    return QSize( 0, 0 );
}


QString
YQPkgGenericDetailsView::htmlStart()
{
    return "<html><head>"
        "<link rel='stylesheet' type='text/css' href='format.css'>"
        "</head><body>";
}


QString
YQPkgGenericDetailsView::htmlEnd()
{
    return "</body></html>";
}


QString
YQPkgGenericDetailsView::htmlHeading( ZyppSel selectable, Qt::Alignment alignment )
{
    if ( ! selectable )
        return "";

    ZyppObj zyppObj = selectable->theObj();

    if ( ! zyppObj )
        return "";

    QString summary = fromUTF8( zyppObj->summary() );

    QString align;

    switch ( alignment )
    {
        case Qt::AlignLeft:
            align = "left";
            break;

        case Qt::AlignCenter:
        case Qt::AlignHCenter:
            align = "center";
            break;

        case Qt::AlignRight:
            align = "right";
            break;

        default:
            align = "left";
            break;
    }


    // Need to wrap the content into a table to work around known Qt RichText
    // problems with padding and margins. Yes, this is crazy.

    QString html = "<table class='pkg-heading'";
    html += QString( " align='%1'" ).arg( align );
    html += ">"; // close <table ...>
    html += "<tr><td>";

    html += "<b>" + fromUTF8( zyppObj->name() ) + "</b>";

    if ( ! summary.isEmpty() )
        html += " - " + summary;

    html += "</td></tr></table>";

    return html;
}



QString
YQPkgGenericDetailsView::htmlEscape( const QString & plainText )
{
    QString html = plainText;
    // logDebug() << "Escaping \"" << plainText << "\"" << endl;

    html.replace( "&", "&amp;" );
    html.replace( "<", "&lt;" );
    html.replace( ">", "&gt;" );

    return html;
}


QString
YQPkgGenericDetailsView::table( const QString & contents,
                                const QString & cssClassName )
{
    QString html = "<table class='";
    html +=  cssClassName.isEmpty() ? QString( "stats" ) : cssClassName;
    html += "'>" + contents + "</table>";

    return html;
}


QString
YQPkgGenericDetailsView::row( const QString & contents )
{
    return "<tr>" + contents + "</tr>";
}


QString
YQPkgGenericDetailsView::cell( const QString & contents )
{
    QString html = htmlEscape( contents );
    return "<td>" + html + "</td>";
}


QString
YQPkgGenericDetailsView::cell( const string & contents )
{
    return cell( fromUTF8( contents ) );
}


QString
YQPkgGenericDetailsView::cell( int contents )
{
    return QString( "<td>%1</td>" ).arg( contents );
}


QString
YQPkgGenericDetailsView::cell( const zypp::Date & date )
{
    return cell( ( (time_t) date == (time_t) 0 ? "" : date.asString() ) );
}


QString
YQPkgGenericDetailsView::hcell( QString contents )
{
    return "<td>" + contents + "</td>";
}


QString
YQPkgGenericDetailsView::pkgCategoryLine( ZyppSel selectable ) const
{
    PkgCategory pkgCategory( selectable );
    QStringList categories = pkgCategory.categories();

    if ( categories.isEmpty() )
        return "<br>";

    QString spacing = QString( "&nbsp;" ).repeated( 5 );
    QString line;
    int     count = 0;

    for ( QString cat: categories )
    {
        if ( ++count > _maxPkgCategoriesCount )
            break;

        if ( ! line.isEmpty() )
            line += spacing;

        line += QString( "[%1]" ).arg( cat );
    }


    // Need to wrap the content into a table to work around known Qt RichText
    // problems with padding and margins. Yes, this is crazy.

    QString html = "<table class='pkg-categories'>";
    html += "<tr><td>";
    html += "<b>" + line + "</b>";
    html += "</td></tr></table>";

    return html;
}


void YQPkgGenericDetailsView::readSettings()
{
    QSettings settings;
    settings.beginGroup( "PkgDetailsViews" );
    _maxPkgCategoriesCount = settings.value( "maxPkgCategoriesCount", 999 ).toInt();

    settings.endGroup();
}


void YQPkgGenericDetailsView::writeSettings()
{
    QSettings settings;
    settings.beginGroup( "PkgDetailsViews" );
    settings.setValue( "maxPkgCategoriesCount", _maxPkgCategoriesCount );
    settings.endGroup();
}
