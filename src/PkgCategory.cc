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
#include "GamePatterns.h"
#include "Logger.h"
#include "YQi18n.h"
#include "utf8.h"
#include "PkgCategory.h"


using zypp::Capability;
using zypp::Capabilities;


PkgCategory::PkgCategory( ZyppSel sel )
{
    init();

    if ( ! sel )
        return;

    ZyppPkg pkg = tryCastToZyppPkg( sel->theObj() );

    if ( ! pkg )
        return;

    _isValid = true;
    QString name = fromUTF8( sel->name() );

    if ( isLibPkg( name ) )
        return;

    if ( isKnownNonApp( name ) )
        return;

    checkApp( pkg );
    checkGame( pkg, name );
    checkToolkit( pkg );

    fixupKnownCategories( name );
    fixupKnownToolkits  ( name );
}


PkgCategory::PkgCategory()
{
    init();
}


void
PkgCategory::init()
{
    _isValid       = false;

    _isApp         = false;
    _isDesktopApp  = false;
    _isLib         = false;
    _isGame        = false;

    _usesQt        = false;
    _usesKde       = false;
    _usesGtk       = false;
    _usesWxWidgets = false;

    _usesTk        = false;
    _usesAthena3d  = false;
    _usesAthena    = false;

    _usesSdl       = false;
    _usesOpenGl    = false;
    _usesX11       = false;

    _usesNCurses   = false;
    _usesTextMode  = false;

    _qtMajorVersion  = -1;
    _kdeMajorVersion = -1;
    _gtkMajorVersion = -1;
    _sdlMajorVersion = -1;
}


bool
PkgCategory::checkApp( ZyppPkg pkg )
{
    _isApp = providesApplication( pkg );

    static const QRegularExpression desktopAppRegExp ( "application\\(.*\\.desktop\\)" );
    Capabilities provides = pkg->dep_provides();
    _isDesktopApp = hasCapability( provides, desktopAppRegExp );

    return _isApp || _isDesktopApp;
}


bool
PkgCategory::checkGame( ZyppPkg pkg, const QString & pkgName )
{
    _isGame = hasGamesRpmGroup( pkg ) || GamePatterns::contains( pkgName );

    return _isGame;
}


bool
PkgCategory::isLibPkg( const QString & name )
{
    _isLib = name.startsWith( "lib" ) &&
        ! name.startsWith( "libreoffice", Qt::CaseInsensitive );

    return _isLib;
}


bool
PkgCategory::providesApplication( ZyppPkg pkg ) const
{
    if ( ! pkg )
        return false;

    // We might need this very often, and it won't ever change, so cache it in a static const.
    static const zypp::IdString applicationToken( "application()" );

    // Taken from <zypp/sat/Solvable.h>
    Capability capApp = pkg->dep_provides().findFirstMatch( Capability( applicationToken.id() ) );

    return ! capApp.empty();
}


bool
PkgCategory::hasGamesRpmGroup( ZyppPkg pkg ) const
{
    if ( ! pkg )
        return false;

    QString rpmGroup = fromUTF8( pkg->group() );

    return rpmGroup.startsWith( "Amusements/Games", Qt::CaseInsensitive );
}


void
PkgCategory::checkToolkit( ZyppPkg pkg )
{
    if ( ! pkg )
        return;

    Capabilities depRequires = pkg->dep_requires(); // 'requires' is a reserved word in C++20

    // Regexps. Note that capture group #0 is the entire match.
    // #1 is the first (...) expression.
    //
    // Keeping the regexps as static because they are expensive to construct,
    // and we will need them often.

    static const QRegularExpression::PatternOption CI( QRegularExpression::CaseInsensitiveOption );

    static const QRegularExpression kdeRegExp       ( "^libKF(\\d+).*"             );
    static const QRegularExpression qtRegExp        ( "^libQt(\\d+)(Widgets|Gui|Qml)\\.so.*" );
    static const QRegularExpression pyQtRegExp      ( "^python.*[Qq]t(\\d+).*"     );
    static const QRegularExpression libgtkRegExp    ( "^libgtk-(\\d+).*"           );
    static const QRegularExpression gtkRegExp       ( "^[Gg]tk(\\d+)\\b.*"         );
    static const QRegularExpression perlGtkRegExp   ( "^perl-[Gg]tk(\\d+).*"       );
    static const QRegularExpression perlGtkRegExp2  ( "^perl\\([Gg]tk(\\d+)\\).*"  );

    static const QRegularExpression wxGtkRegExp     ( "^libwx_gtk(\\d+).*core.*"   );
    static const QRegularExpression wxPyGtkRegExp   ( "^python(\\d+)-wxPython.*"   );
    static const QRegularExpression tkRegExp        ( "^(tk|libtk).*"              );
    static const QRegularExpression athena3dRegExp  ( "^libXaw3d\\.so.*"           );
    static const QRegularExpression athenaRegExp    ( "^libXaw\\.so.*"             );

    static const QRegularExpression sdlRegExp       ( "^libSDL(\\d*).*"            );
    static const QRegularExpression libCairoRegExp  ( "^libcairo\\.so.*"           );
    static const QRegularExpression pyCairoRegExp   ( "^python\\d+-(py)?cairo\\b.*", CI );
    static const QRegularExpression perlCairoRegExp ( "^perl-Cairo.*"              );
    static const QRegularExpression libVulkanRegExp ( "^libvulkan\\.so.*"          );
    static const QRegularExpression pyVulkanRegExp  ( "^python\\d+-vulkan.*", CI   );
    static const QRegularExpression openGlRegExp    ( "^lib(OpenGL|GL|GLX)\\.so.*" );
    static const QRegularExpression x11RegExp       ( "^libX11\\.so.*"             );
    static const QRegularExpression libNcursesRegExp( "^libncurses.?\\.so.*"       );
    static const QRegularExpression pyCursesRegExp  ( "^python\\d+-curses.*"       );

    _usesKde = hasCapability( depRequires, kdeRegExp, 1, &_kdeMajorVersion );

    _usesQt  =
        hasCapability( depRequires, qtRegExp,       1, &_qtMajorVersion  ) ||
        hasCapability( depRequires, pyQtRegExp,     1, &_qtMajorVersion  );

    _usesGtk =
        hasCapability( depRequires, libgtkRegExp,   1, &_gtkMajorVersion ) ||
        hasCapability( depRequires, gtkRegExp,      1, &_gtkMajorVersion ) ||
        hasCapability( depRequires, perlGtkRegExp,  1, &_gtkMajorVersion ) ||
        hasCapability( depRequires, perlGtkRegExp2, 1, &_gtkMajorVersion );

    int8_t wxVersion = 0;

    _usesWxWidgets =
        hasCapability( depRequires, wxGtkRegExp, 1, &wxVersion ) ||
        hasCapability( depRequires, wxPyGtkRegExp );

    if ( _usesWxWidgets && ! _usesGtk )
    {
        _usesGtk = true;
        _gtkMajorVersion = wxVersion;
    }

    _usesTk       = hasCapability( depRequires, tkRegExp       );
    _usesAthena3d = hasCapability( depRequires, athena3dRegExp );
    _usesAthena   = hasCapability( depRequires, athenaRegExp   );


    _usesCairo =
        hasCapability( depRequires, libCairoRegExp  ) ||
        hasCapability( depRequires, pyCairoRegExp   ) ||
        hasCapability( depRequires, perlCairoRegExp );

    _usesVulkan =
        hasCapability( depRequires, libVulkanRegExp ) ||
        hasCapability( depRequires, pyVulkanRegExp  );

    _usesSdl      = hasCapability( depRequires, sdlRegExp, 1, &_sdlMajorVersion );
    _usesOpenGl   = hasCapability( depRequires, openGlRegExp  );
    _usesX11      = hasCapability( depRequires, x11RegExp     );

    _usesNCurses  =
        hasCapability( depRequires, libNcursesRegExp ) ||
        hasCapability( depRequires, pyCursesRegExp   );
}


bool
PkgCategory::hasCapability( const Capabilities       & capabilities,
                            const QRegularExpression & regExp,
                            int      subMatchNo,
                            int8_t * ret_version ) const
{
    bool foundMatch = false;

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

    for ( Capabilities::const_iterator it = capabilities.begin();
          it != capabilities.end();
          ++it )
    {
        QString capability = fromUTF8( (*it).asString() );
        QRegularExpressionMatch match = regExp.match( capability );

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
                 version > 0 && version <= 127 && // int8_t, i.e. signed char!
                 version > highestVersion )
            {
                highestVersion = (int8_t) version;
            }

            *ret_version = highestVersion;
        }
    }

    return foundMatch;
}


bool
PkgCategory::isKnownNonApp( const QString & name )
{
    if ( name.contains( "plugin", Qt::CaseInsensitive ) &&
         ! name.startsWith( "xfce" ) )
    {
        return true;
    }

    if ( name.contains( "font", Qt::CaseInsensitive ) &&
         ! name.startsWith( "font", Qt::CaseInsensitive ) )
    {
        return true;
    }

    if ( name.contains( "-lang", Qt::CaseInsensitive ) )
        return true;

    if ( name.contains( "codec", Qt::CaseInsensitive ) )
        return true;

    if ( name.startsWith( "yast2" ) || name.contains( "autoyast" ) )
        return true;

    return false;
}


void
PkgCategory::fixupKnownCategories( const QString & name )
{
    fixupKnownGamesCategories   ( name );
    fixupKnownNonGamesCategories( name );
}


void
PkgCategory::fixupKnownToolkits( const QString & name )
{
    fixupKnownGamesToolkits   ( name );
    fixupKnownNonGamesToolkits( name );
}


void
PkgCategory::fixupKnownGamesCategories( const QString & name )
{
    if ( _isGame )
        return;

    // Known games that are not marked as such
    // (no "Amusements/Games" RPM group and not in a "games" pattern)

    if ( name == "blinken"    ||
         name == "bomber"     ||
         name == "bs"         ||
         name == "cdogs-sdl"  ||
         name == "domination" ||
         name == "galaxis"    ||
         name == "gnubg"      ||
         name == "gnugo"      ||
         name == "golly"      ||
         name == "kajongg"    ||
         name == "kanagram"   ||
         name == "khangman"   ||
         name == "klettres"   ||
         name == "naev"       ||
         name == "nbsdgames"  ||
         name == "ninvaders"  ||
         name == "openxcom"      )
    {
        _isGame = true;
    }
}


void
PkgCategory::fixupKnownNonGamesCategories( const QString & name )
{
    if ( ! _isGame )
        return;

    if ( name.endsWith( "data",   Qt::CaseInsensitive ) ||
         name.endsWith( "server", Qt::CaseInsensitive ) ||
         name.endsWith( "bash-completion"             )    )
    {
        _isGame = false;
        return;
    }

    if ( name == "jag-editor"  ||    // Level editor
         name == "gemrb"       ||    // Game engine
         name == "lcurse"      ||    // Game add-on manager for WoW
         name == "minigalaxy"  ||    // Game launcher for GoG
         name == "PlayOnLinux" ||    // Game launcher
         name == "steam"       ||    // Game launcher
         name == "steamcmd"    ||    // Game launcher
         name == "pgn-extract" ||    // Game files extractor
         name == "gamescope"   ||    // Wayland compositor
         name == "waywall"        )  // Wayland compositor
    {
        _isGame = false;
    }
}


void
PkgCategory::fixupKnownGamesToolkits( const QString & name )
{
    if ( ! _isGame )
        return;

    if ( name == "0verkill" )
    {
        _usesTextMode = true;
    }
    else if ( name == "flare-game" )
    {
        // requires 'flare-engine' ('flare') -> requires libSDL2
        _usesSdl         = true;
        _sdlMajorVersion = 2;
    }
    else if ( name == "gnugo" )
    {
        _usesTextMode = true;
    }
    else if ( name == "minetest-game" )
    {
        // requires 'minetest-runtime' -> provided by 'luanti'
        _usesOpenGl      = true;
        _usesSdl         = true;
        _sdlMajorVersion = 2;
    }
    else if ( name == "mrrescue" )
    {
        // requires 'love' -> requires 'libSDL2'
        _usesSdl         = true;
        _sdlMajorVersion = 2;
    }
    else if ( name == "nudoku" )
    {
        // Even the summary says it's an NCurses game.
        // No idea why they link libcairo against it.
        _usesCairo = false;
    }
    else if ( name == "opensurge" )
    {
        // requires 'liballegro' -> requires 'libX11'
        _usesX11 = true;
    }
    else if ( name == "unknown-horizons" )
    {
        // requires 'python3-fife' -> requires 'libGL', 'libSDL2'
        _usesOpenGl      = true;
        _usesSdl         = true;
        _sdlMajorVersion = 2;
    }
    else if ( name == "vitetris" )
    {
        _usesTextMode = true;
    }
    else if ( name == "yamagi-quake2-ctf" )
    {
        // requires 'yamagi-quake2' -> requires 'openGL'
        _usesOpenGl = true;
    }
}


void
PkgCategory::fixupKnownNonGamesToolkits( const QString & name )
{
    if ( _isGame )
        return;

    if ( name == "amfora" ||
         name == "mc"        )
    {
        _usesTextMode = true;
        return;
    }

    if ( name == "audacious" )
    {
        // requires 'audacious-plugins' -> requires 'Qt6', ...
        _usesQt = true;
        _qtMajorVersion = 6;

        _usesOpenGl = true;
        _usesCairo  = true;

        _usesSdl    = true;
        _sdlMajorVersion = 3;
    }
    else if ( name == "ImHex" )
    {
        // requires 'libglfw'
        _usesOpenGl = true;
    }
    else if ( name == "vlc-qt" )
    {
        _isApp = true;
    }
    else if ( name == "xterm" )
    {
        // requires 'xterm-bin' -> requires 'libX...'
        _usesX11 = true;
    }
}


QStringList
PkgCategory::categories() const
{
    QStringList cat;

    if ( isApp() || isDesktopApp() || isGame() )
    {
        if ( isGame() )
        {
            if      ( isGraphicsGame() )  cat << _( "Graphics Game"  );
            else if ( isTextModeGame() )  cat << _( "Text Mode Game" );
            else if ( isDesktopApp()   )  cat << _( "Game"           );
        }
        else // ! isGame()
        {
            if      ( isGuiApp()     )  cat << _( "GUI App"     );
            else if ( isDesktopApp() )  cat << _( "Desktop App" );
            else if ( isTuiApp()     )  cat << _( "TUI App"     );
            else if ( isApp()        )  cat << _( "App"         );
        }

        // The toolkit names are intentionally not translated.

        if ( usesKde() )
            cat << toolkitWithVersion( "KDE", kdeVersion() );

        if ( usesQt() )
            cat << toolkitWithVersion( "Qt",  qtVersion()  );

        if ( usesGtk() )
            cat << toolkitWithVersion( "Gtk", gtkVersion() );

        if ( usesWxWidgets() )
            cat << "wxWidgets";

        if ( usesTk() )
            cat << "Tk";

        if ( usesAthena3d() )
            cat << "Athena 3D";

        if ( usesAthena() )
            cat << "Athena";

        if ( usesSdl() )
            cat << toolkitWithVersion( "SDL", sdlVersion() );

        if ( usesCairo() )
            cat << "Cairo";

        if ( usesVulkan() )
            cat << "Vulkan";

        if ( usesOpenGl() )
            cat << "OpenGL";

        if ( ! usesGuiToolkit()     &&
             ! usesVectorGraphics() &&
             usesX11() )
        {
            cat << "libX11";
        }

        if ( ! usesGuiToolkit()       &&
             ! usesLowLevelGraphics() &&
             usesNCurses() )
        {
            cat << "NCurses";
        }

        if ( isApp()         &&
             usesTextMode()  &&
             ! usesNCurses() &&
             ! isGame()         )
        {
            cat << "Text Mode";
        }
    }

    return cat;
}


QString
PkgCategory::toolkitWithVersion( const QString & toolkit, int version ) const
{
    QString result = toolkit;

    if ( version > 0 )
        result += QString::number( version );

    return result;
}
