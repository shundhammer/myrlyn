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


#include <QBuffer>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSettings>

#include <zypp/Package.h>
#include <zypp/Patch.h>
#include <zypp/PoolItem.h>
#include <zypp/ResObject.h>
#include <zypp/ui/Selectable.h>

#include "Logger.h"
#include "QY2IconLoader.h"
#include "YQi18n.h"
#include "utf8.h"

#include "YQPkgDescriptionDialog.h"
#include "YQPkgDescriptionView.h"

#define DESKTOP_TRANSLATIONS    "desktop_translations"



YQPkgDescriptionView::YQPkgDescriptionView( QWidget * parent )
    : YQPkgGenericDetailsView( parent )
{

}


YQPkgDescriptionView::~YQPkgDescriptionView()
{
    // NOP
}


void
YQPkgDescriptionView::showDetails( ZyppSel selectable )
{
    _selectable = selectable;

    if ( ! selectable )
    {
        clear();
        return;
    }

    QString html = htmlStart();
    html += htmlHeading( selectable, Qt::AlignLeft );
    html += pkgCategoryLine( selectable );

    QString description = fromUTF8( selectable->theObj()->description() );

    if ( ! description.contains( "<!-- DT:Rich -->" ) )
        description = simpleHtmlParagraphs( description );

    html += description;

    // if the object is a patch, show the problem references too
    ZyppPatch patch = zypp::asKind<zypp::Patch>( selectable->theObj() );

    if ( patch )
    {
        html += "<p>";
        html += _("References:");
        html += "</p>";
        html +=  "<ul>";

        for ( zypp::Patch::ReferenceIterator it = patch->referencesBegin();
              it != patch->referencesEnd();
              ++it )
        {
            html +=  QString( "<li>%1 (%2): %3</li>" )
                .arg( it.id().c_str() )
                .arg( it.type().c_str() )
                .arg( it.title().c_str() );
        }

        html += "</ul>";
    }


    // Show application names and icons from desktop files if available

    ZyppPkg installed = tryCastToZyppPkg( selectable->installedObj() );

    if ( installed )
    {
        zypp::Package::FileList fileList( installed->filelist() );
        std::list<std::string> tmp( fileList.begin(), fileList.end() );
        html += applicationIconList( tmp );
    }

    html += htmlEnd();
    setHtml( html );
}



QString YQPkgDescriptionView::simpleHtmlParagraphs( QString text )
{
    bool inUnorderedList = false;
    QString html = "<p>";

    const QStringList lines = text.trimmed().split( '\n', Qt::KeepEmptyParts );

    for ( const QString & lineText : lines )
    {
        QString line = htmlEscape( lineText ).trimmed();

        if ( line.isEmpty() )
        {
            if ( inUnorderedList )
            {
                html += "</li></ul>";
                inUnorderedList = false;
            }
            else
            {
                html += "</p><p>";
            }
        }

        if ( line.startsWith( "- " ) ||
             line.startsWith( "* " )    )
        {
            if ( inUnorderedList )
            {
                html += "</li>";
            }
            else
            {
                inUnorderedList = true;
                html += "<ul>";
            }

            line.removeFirst();
            html += "<li>" + line;
        }
        else
        {
            html += " " + line;
        }

    }

    html += "</p>";

    return html;
}


QString
YQPkgDescriptionView::applicationIconList( const list<string> & fileList )
{
    QString html;
    QStringList desktopFiles = findDesktopFiles( fileList );

    if ( desktopFiles.isEmpty() )
        return QString();

    for ( int i = 0; i < desktopFiles.size(); ++i )
    {
        _desktopParser.parse( desktopFiles[ i ] );

        if ( ! _desktopParser.ok() )
            continue;

        QIcon icon = QY2IconLoader::loadIcon( _desktopParser.iconName() );

        if ( icon.isNull() )
            continue;

        html += "<tr>";
        html += "<td valign='middle' align='center'>";
        html += base64EncodeIcon( icon );
        html += "</td>";

        html += "<td valign='middle' align='left'>";
        html += "<b>" + _desktopParser.name() + "</b>";
        html += "</td>";
        html += "</tr>";
    }

    if ( ! html.isEmpty() )
    {
        html =  "<i>" +_( "This package contains: " ) + "</i><br>"
             + "<table border='0'>"
             + html
             + "</table>";
    }

    return "<p>" + html + "</p>";
}


QString
YQPkgDescriptionView::base64EncodeIcon( const QIcon & icon ) const
{
    QPixmap    pixmap = icon.pixmap( 32 );
    QByteArray byteArray;
    QBuffer    buffer( &byteArray );
    pixmap.save( &buffer, "PNG" );

    QString html = "<img src=\"data:image/png;base64,";
    html += byteArray.toBase64();
    html += "\">";

    return html;
}


QStringList
YQPkgDescriptionView::findDesktopFiles( const list<string> & fileList ) const
{
    QStringList desktopFiles;

    for ( string filename_str: fileList )
    {
        QString filename = fromUTF8( filename_str );

        if ( filename.endsWith( ".desktop" ) &&
             filename.startsWith( "/usr/share/applications" ) )

            // No need to check other paths: They are templates, autostart
            // entries, or other things that won't appear in the desktop
            // environment menu, or not installed by a package (like the user's
            // personal .desktop files in the home directory).
        {
            desktopFiles << filename;
        }
    }

    return desktopFiles;
}

