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
#define DESKTOP_FILE_DIR        "\\/share\\/applications\\/.*\\.desktop$" // RegularExpression



YQPkgDescriptionView::YQPkgDescriptionView( QWidget * parent )
    : YQPkgGenericDetailsView( parent )
{
    initLang();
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
    bool foundAuthorsList = false;
    QString html = "<p>";

    const QStringList lines = text.trimmed().split( '\n', Qt::KeepEmptyParts );

    for ( const QString & lineText : lines )
    {
        QString line = htmlEscape( lineText ).trimmed();

        if ( line.startsWith("* ") || line.startsWith("- ") || line.startsWith("# ") )
        {
            line = "<li>" +  line + "</li>";
        }

        if ( line.startsWith( "Authors:" ) )
        {
            line = "<p><b>" + line + "</b><ul>";
            foundAuthorsList = true;
        }

        if ( foundAuthorsList )
        {
            if ( ! line.startsWith( "-----" ) && ! line.isEmpty() )
                html += "<li>" + line + "</li>";
        }
        else
        {
            if ( line.isEmpty() )
                html += "</p><p>";
            else
                html += " " + line;
        }
    }

    if ( foundAuthorsList )
        html += "</ul>";

    html += "</p>";

    return html;
}


#if 0
// FIXME: Check if 'pkg:' URLs are still a thing in any SUSE distro.
// Probably not.

void
YQPkgDescriptionView::showLink( const QUrl & url )
{
    if ( url.scheme() == "pkg" )
    {
        QString pkgName = url.authority();
        logInfo() << "Hyperlinking to package \"" << pkgName << "\"" << endl;
        YQPkgDescriptionDialog::showDescriptionDialog( pkgName );
    }
    else
    {
        logError() << "Protocol not supported - can't follow hyperlink \""
                   << url.toString() << "\"" << endl;
    }
}


void
YQPkgDescriptionView::setSource( const QUrl & url )
{
    showLink( url );
}
#endif


QString
YQPkgDescriptionView::applicationIconList( const list<string> & fileList ) const
{
    QString html = "";
    QMap<QString, QString> desktopEntries;

    QStringList desktopFiles = findDesktopFiles( fileList );

    if ( desktopFiles.size() == 0 )
        return QString();

    // headline for a list of application icons that belong to a selected package

    for ( int i = 0; i < desktopFiles.size(); ++i )
    {
        desktopEntries = readDesktopFile( desktopFiles[i] );

        QIcon icon = QY2IconLoader::loadIcon( desktopEntries["Icon"] );

        if ( ! icon.isNull() )
        {
            QPixmap pixmap = icon.pixmap(32);
            QByteArray byteArray;
            QBuffer buffer(&byteArray);
            pixmap.save(&buffer, "PNG");

            html += "<tr><td valign='middle' align='center'>";
            html += QString("<td><img src=\"data:image/png;base64,") + byteArray.toBase64() + QString( "\">" );
            html += "</td><td valign='middle' align='left'>";
            html += "<b>" + desktopEntries[ "Name" ] + "</b>";
            html += "</td></tr>";
        }
    }

    if ( ! html.isEmpty() )
    {
        html =  _("This package contains: ")
             + "<table border='0'>"
             + html
             + "</table>";
    }

    return "<p>" + html + "</p>";
}


QMap<QString, QString>
YQPkgDescriptionView::readDesktopFile( const QString & fileName ) const
{
    QMap<QString, QString> desktopEntries;
    QString name;

    QSettings file( fileName, QSettings::IniFormat );
    file.beginGroup( "Desktop Entry" );
    desktopEntries["Icon"] = file.value( "Icon" ).toString();
    desktopEntries["Exec"] = file.value( "Exec" ).toString();

    // translate Name
    name = file.value( QString( "Name[%1]" ).arg( _langWithCountry ) ).toString();

    if ( name.isEmpty() )
        name= file.value( QString( "Name[%1]" ).arg( _lang ) ).toString() ;

    if ( name.isEmpty() )
    {
        QFileInfo fileInfo (fileName);
        QString msgid = QString( "Name(%1)" ).arg( fileInfo.fileName() );
        msgid += ": ";
        msgid += file.value( QString( "Name" )).toString();
        name = QString::fromUtf8( dgettext( DESKTOP_TRANSLATIONS, msgid.toLatin1() ) );

        if ( name == msgid )
            name = "";
    }
    if ( name.isEmpty() )
        name= file.value( QString( "Name" ) ).toString() ;

    desktopEntries[ "Name" ] = name;

    file.endGroup();

    return desktopEntries;
}


QStringList
YQPkgDescriptionView::findDesktopFiles( const list<string> & fileList ) const
{
    QStringList desktopFiles;

    for ( list<string>::const_iterator it = fileList.begin();
            it != fileList.end();
          ++it )
    {
        QString line = fromUTF8( *it );

        if ( line.contains( QRegularExpression( DESKTOP_FILE_DIR ) ) )
            desktopFiles << line;
    }

    return desktopFiles;
}


void YQPkgDescriptionView::initLang()
{
    const char *lang_cstr = getenv( "LANG" );

    if ( lang_cstr )
    {
        _langWithCountry = lang_cstr;

         // remove .utf8 / @euro etc.
        _langWithCountry.replace( QRegularExpression( "[@\\.].*$" ), "" );

        _lang = _langWithCountry;
        _lang.replace( QRegularExpression( "_.*$" ), "" ); // remove _DE etc.
    }
}
