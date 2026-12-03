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

#include "Logger.h"
#include "SysUtil.h"
#include "YQi18n.h"
#include "utf8.h"
#include "YQPkgFileListView.h"


#define MAX_LINES 500

using std::list;
using std::string;
using zypp::ByteCount;


YQPkgFileListView::YQPkgFileListView( QWidget * parent )
    : YQPkgGenericDetailsView( parent )
    , _enableOpenInQDirStat( true )
{
    readSettings();

    connect( this, SIGNAL( anchorClicked( QUrl ) ),
             this, SLOT  ( linkClicked  ( QUrl ) ) );
}


YQPkgFileListView::~YQPkgFileListView()
{
    writeSettings();
}


void
YQPkgFileListView::showDetails( ZyppSel selectable )
{
    _selectable = selectable;

    if ( ! selectable )
    {
        clear();
        return;
    }

    QString html = htmlHeading( selectable, Qt::AlignLeft );
    ZyppPkg installed = tryCastToZyppPkg( selectable->installedObj() );

    if ( installed )
    {
        zypp::Package::FileList fileList( installed->filelist() );
        list<string> stringList( fileList.begin(), fileList.end() );

        if ( _enableOpenInQDirStat          &&
             SysUtil::canOpenInQDirStat()   &&
             ! isTrivialPackage( installed )   )
        {
            html += qdirstatLink( installed );
        }

        html += formatFileList( stringList );
    }
    else
    {
        html += "<p><i>" + _( "Information only available for installed packages." ) + "</i></p>";
    }

    setHtml( html );
}



QString
YQPkgFileListView::formatFileList( const list<string> & fileList ) const
{
    if ( fileList.empty() )
        return "";

    QString  html;
    unsigned lineCount = 0;

    for ( list<string>::const_iterator it = fileList.begin();
          it != fileList.end() && lineCount < MAX_LINES;
          ++it, ++lineCount )
    {
        QString line = htmlEscape( fromUTF8( *it ) );

        if ( line.contains( "/bin/"  ) ||
             line.contains( "/sbin/" )   )
        {
            line = "<b>" + line + "</b>";
        }

        html += line + "<br>";
    }

    if ( fileList.size() > MAX_LINES )
    {
        html += "...<br>";
        html += "...<br>";
    }
    else
    {
        html += "<br>" + _( "%1 files total" ).arg( (unsigned long) fileList.size() );
    }

    return "<p>" + html + "</p>";
}


bool
YQPkgFileListView::isTrivialPackage( ZyppPkg pkg ) const
{
    int       filesCount = pkg->filelist().size();
    ByteCount pkgSize    = pkg->installSize();
    QString   pkgName    = fromUTF8( pkg->name() );

    if ( filesCount <= 3 )
        return true;

    if ( pkgName.endsWith( "-devel" ) && filesCount >= 10 )
        return false;

    if ( pkgName.startsWith( "lib" ) && filesCount < 20 )
        return true;

    if ( filesCount < 10 && pkgSize <= ByteCount( 512, ByteCount::KiB ) )
        return true;

    return false;
}


void
YQPkgFileListView::linkClicked( const QUrl & url )
{
    logDebug() << "Link clicked: " << url.toString() << endl;

    if ( url.scheme() == "qdirstat" )
    {
        QString pkg = url.path();

        // 'qdirstat pkg:=foo' for an exact match is buggy as a comand line
        // argument as this feature is added, so using a regexp instead is the
        // next best thing.

        QString qdirstatArg = QString( "pkg:/^%1$" ).arg( pkg );
        SysUtil::openInQDirStat( qdirstatArg );
    }
    else
    {
        logError() << "Unknown URL scheme " << url.scheme() << endl;
    }
}


QString
YQPkgFileListView::qdirstatLink( ZyppPkg pkg ) const
{
    QString linkTarget = QString( "qdirstat:%1" ).arg( fromUTF8( pkg->name() ) );

    QString html = "<p align='left'>";
    html += QString( "<a href='%1'>" ).arg( linkTarget );
    html += _( "Open package in QDirStat" );
    html += "</<a>";
    html += "</p>";

    return html;
}


void YQPkgFileListView::readSettings()
{
    QSettings settings;
    settings.beginGroup( "FileListView" );
    _enableOpenInQDirStat = settings.value( "enableOpenInQDirStat", true ).toBool();
    settings.endGroup();

    if ( ! _enableOpenInQDirStat )
        logInfo() << "Opening a package's file list in QDirStat "
                  << "is disabled in the configuration file" << endl;
}


void YQPkgFileListView::writeSettings()
{
    QSettings settings;
    settings.beginGroup( "FileListView" );
    settings.setValue( "enableOpenInQDirStat", _enableOpenInQDirStat );
    settings.endGroup();
}
