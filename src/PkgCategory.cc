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


#include <QRegularExpression>
#include <QtMinMax>

#include "Exception.h"
#include "Logger.h"
#include "YQi18n.h"
#include "utf8.h"
#include "PkgCategory.h"

using zypp::Capability;
using zypp::Capabilities;


PkgCategory::PkgCategory( ZyppSel sel ):
    _isApp( false ),
    _isLib( false ),
    _usesQt( false ),
    _usesKde( false ),
    _usesGtk( false ),
    _usesTk( false ),
    _usesAthena3d( false ),
    _usesAthena( false ),
    _qtMajorVersion( -1 ),
    _kdeMajorVersion( -1 ),
    _gtkMajorVersion( -1 )
{
    if ( ! sel )
        return;

    _name = fromUTF8( sel->name() );
    ZyppObj obj = sel->theObj();

    if ( isLibPkg( _name ) )
        return;

    _isApp = providesApplication( obj );
    checkAppToolkit( obj );
}


bool PkgCategory::isLibPkg( const QString & name )
{
    _isLib =name.startsWith( "lib" ) &&
        ! name.startsWith( "libreoffice", Qt::CaseInsensitive );

    return _isLib;
}


bool PkgCategory::providesApplication( ZyppObj obj ) const
{
    if ( ! obj )
        return false;

    // We might need this very often, and it won't ever change, so cache it in a static const.
    static const zypp::IdString applicationToken( "application()" );

    // Taken from <zypp/sat/Solvable.h>
    Capability capApp = obj->dep_provides().findFirstMatch( Capability( applicationToken.id() ) );

    return ! capApp.empty();
}


void PkgCategory::checkAppToolkit( ZyppObj obj )
{
    Capabilities req = obj->dep_requires();

    // Regexps. Note that capture group #0 is the entire match.
    // #1 is the first (...) expression.
    //
    // Keeping the regexps as static because they are expensive to construct,
    // and we will need them often.

    static const QRegularExpression qtRegExp ( "^libQt(\\d+)Widgets.*" );
    static const QRegularExpression kdeRegExp( "^libKF(\\d+).*"        );
    static const QRegularExpression gtkRegExp( "^libgtk-(\\d+).*"      );
    static const QRegularExpression tkRegExp      ( "^(tk|libtk).*"    );
    static const QRegularExpression athena3dRegExp( "^libXaw3d\\.so.*" );
    static const QRegularExpression athenaRegExp  ( "^libXaw\\.so.*"   );

    _usesQt  = hasRequires( req, qtRegExp,  1, &_qtMajorVersion  );
    _usesKde = hasRequires( req, kdeRegExp, 1, &_kdeMajorVersion );
    _usesGtk = hasRequires( req, gtkRegExp, 1, &_gtkMajorVersion );

    _usesTk       = hasRequires( req, tkRegExp       );
    _usesAthena3d = hasRequires( req, athena3dRegExp );
    _usesAthena   = hasRequires( req, athenaRegExp   );

    if ( _usesQt || _usesKde || _usesGtk ||
         _usesTk || _usesAthena3d || _usesAthena )
    {
        _isApp = true;
    }
}


bool PkgCategory::hasRequires( const Capabilities       & req,
                               const QRegularExpression & regExp,
                               int      subMatchNo,
                               int8_t * ret_version ) const
{
    bool foundMatch     = false;

    if ( ! regExp.isValid() )
    {
        logError() << "Invalid regexp \"" << regExp.pattern()
                   << "\": " << regExp.errorString()
                   << endl;
        return foundMatch;
    }

    if ( subMatchNo >= 0 && subMatchNo > regExp.captureCount() )
    {
        logError() << "Invalid subMatchNo " << subMatchNo
                   << " in regexp \"" << regExp.pattern()
                   << "\"; max: " << regExp.captureCount()
                   << endl;
        return foundMatch;
    }

    int8_t highestVersion = 0;

    for ( Capabilities::const_iterator it = req.begin();
          it != req.end();
          ++it )
    {
        QString cap = fromUTF8( (*it).asString() );
        QRegularExpressionMatch match = regExp.match( cap );

        if ( match.hasMatch() )
        {
            foundMatch = true;

            if ( ! ret_version || subMatchNo <= 0 ) // No need to search for a higher version number
                return foundMatch;

            //
            // Extract the sub-match (the highest version number)
            //

            QString subMatch = match.captured( subMatchNo );

            bool ok      = true;
            int  version = subMatch.toInt( &ok );

            if ( ok &&
                 version > 0 && version <= 255 &&
                 version > highestVersion )
            {
                highestVersion = (int8_t) version;
            }

            *ret_version = highestVersion;
        }
    }

    return foundMatch;
}


QStringList PkgCategory::categories() const
{
    QStringList cat;

    if ( isLib() )
    {
        cat << _( "Lib" );
        return cat;
    }

    if ( isApp() )
    {
        cat << _( "GUI App" );

        // The toolkit names are intentionally not translated.

        if ( usesKde() )
            cat << toolkitWithVersion( "KDE", kdeVersion() );

        if ( usesQt() )
            cat << toolkitWithVersion( "Qt",  qtVersion()  );

        if ( usesGtk() )
            cat << toolkitWithVersion( "Gtk", gtkVersion() );

        if ( usesTk() )
            cat << "Tk";

        if ( usesAthena3d() )
            cat << "Athena 3D";

        if ( usesAthena() )
            cat << "Athena";
    }

    return cat;
}


QString PkgCategory::toolkitWithVersion( const QString & toolkit, int version ) const
{
    QString result = toolkit;

    if ( version > 0 )
        result += QString::number( version );

    return result;
}
