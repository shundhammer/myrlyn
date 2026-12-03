/*  ---------------------------------------------------------
               __  __            _
              |  \/  |_   _ _ __| |_   _ _ __
              | |\/| | | | | '__| | | | | '_ \
              | |  | | |_| | |  | | |_| | | | |
              |_|  |_|\__, |_|  |_|\__, |_| |_|
                      |___/        |___/
    ---------------------------------------------------------

    Project:  Myrlyn Package Manager GUI
    Copyright (c) 2026 Stefan Hundhammer <Stefan.Hundhammer@gmx.de
    License:  GPL V2 - See file LICENSE for details.

 */


#include <QSettings>
#include <QRegularExpression>

#include "SimpleDesktopParser.h"


SimpleDesktopParser::SimpleDesktopParser()
{
    clear();
    initLang();
}


SimpleDesktopParser::~SimpleDesktopParser()
{
    // NOP
}


void
SimpleDesktopParser::clear()
{
    _ok = false;
    _name.clear();
    _iconName.clear();
}


void
SimpleDesktopParser::initLang()
{
    _langWithCountry = QString::fromUtf8( qgetenv( "LANG" ) );

    if ( _langWithCountry.isEmpty() )
    {
        _lang = "";
        return;
    }

    // remove .utf8 / @euro etc.
    _langWithCountry.replace( QRegularExpression( "[@\\.].*$" ), "" );

    _lang = _langWithCountry;
    _lang.replace( QRegularExpression( "_.*$" ), "" ); // remove _DE etc.
}


void
SimpleDesktopParser::parse( const QString & fileName )
{
    clear();
    _ok = true;

    QSettings desktopFile( fileName, QSettings::IniFormat );
    desktopFile.beginGroup( "Desktop Entry" );

    // Try to get a translated name from the desktop file

    if ( ! _langWithCountry.isEmpty() )
    {
        QString key = QString( "Name[%1]" ).arg( _langWithCountry );
        _name = getVal( desktopFile, key );
    }

    if ( _name.isEmpty() && ! _lang.isEmpty() )
    {
        QString key  = QString( "Name[%1]" ).arg( _lang );
        _name = getVal( desktopFile, key );
    }

    if ( _name.isEmpty() )
        _name = getVal( desktopFile, "Name" );

    _iconName = getVal( desktopFile, "Icon" );
}


bool
SimpleDesktopParser::ok() const
{
    if ( _name.isEmpty()     ) return false;
    if ( _iconName.isEmpty() ) return false;

    return _ok;
}


QString
SimpleDesktopParser::getVal( const QSettings & settings,
                             const QString   & key ) const
{
    return settings.value( key ).toString();
}
