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


#ifndef PkgCategory_h
#define PkgCategory_h

#include <cstdint>   // int8_t
#include <QString>
#include "YQZypp.h"  // ZyppSel, ZyppPkg


/**
 * Package category attributes.
 **/
class PkgCategory
{
public:

    /**
     * Default constructor.
     * This creates an invalid PkgCategory.
     **/
    PkgCategory();

    /**
     * Constructor from a Zypp selectable.
     **/
    PkgCategory( ZyppSel selectable );


    bool    isValid()      const  { return _isValid;         }

    bool    isApp()        const  { return _isApp;           }
    bool    isDesktopApp() const  { return _isDesktopApp;    }
    bool    isLib()        const  { return _isLib;           }
    bool    isGame()       const  { return _isGame;          }

    bool    usesQt()       const  { return _usesQt;          }
    int     qtVersion()    const  { return _qtMajorVersion;  }

    bool    usesKde()      const  { return _usesKde;         }
    int     kdeVersion()   const  { return _kdeMajorVersion; }

    bool    usesGtk()      const  { return _usesGtk;         }
    int     gtkVersion()   const  { return _gtkMajorVersion; }

    bool    usesWxWidgets() const { return _usesWxWidgets;   }
    bool    usesTk()       const  { return _usesTk;          }
    bool    usesAthena3d() const  { return _usesAthena3d;    }
    bool    usesAthena()   const  { return _usesAthena;      }

    bool    usesSdl()      const  { return _usesSdl;         }
    int     sdlVersion()   const  { return _sdlMajorVersion; }

    bool    usesCairo()    const  { return _usesCairo;       }
    bool    usesVulkan()   const  { return _usesVulkan;      }
    bool    usesOpenGl()   const  { return _usesOpenGl;      }
    bool    usesX11()      const  { return _usesX11;         }
    bool    usesNCurses()  const  { return _usesNCurses;     }
    bool    usesTextMode() const  { return _usesTextMode;    }


    bool isGuiApp() const
        {
            return isApp() &&
                ( usesGuiToolkit() ||
                  usesLowLevelGraphics() )
                ;
        }

    bool isTuiApp() const
        {
            return isApp()
                && ! isGuiApp()
                && ! isGame()
                && ( usesNCurses() ||
                     usesTextMode()   )
                ;
        }

    bool isGraphicsGame() const
        {
            return isGame()
                && ( usesGuiToolkit()
                     || usesLowLevelGraphics() )
                ;
        }

    bool isTextModeGame() const
        {
            return isGame()
                && ! isGuiApp()
                && ( usesNCurses() ||
                     usesTextMode()   )
                ;
        }

    bool usesGuiToolkit() const
        {
            return usesQt()
                || usesKde()
                || usesGtk()
                || usesWxWidgets()
                || usesTk()
                || usesAthena3d()
                || usesAthena()
                ;
        }

    bool usesVectorGraphics() const
        {
            return usesSdl()
                || usesCairo()
                || usesVulkan()
                || usesOpenGl()
                ;
        }

    bool usesLowLevelGraphics() const
        {
            return usesSdl()
                || usesCairo()
                || usesOpenGl()
                || usesVulkan()
                || usesX11Only()
                ;
        }

    bool usesX11Only() const
        {
            return usesX11()
                && ! usesGuiToolkit()
                && ! usesSdl()
                && ! usesCairo()
                && ! usesVulkan()
                && ! usesOpenGl();

        }

    /**
     * Return a list of the categories of this package:
     *
     * ["GUI App", "KDE6", "Qt6"]  or
     * ["GUI App", "Gtk4" ]        or
     * ["GUI App", "Athena 3D"]    or
     * ["Lib"]                     or
     * []  (empty list)
     *
     * Texts that are not names ("GUI App", "Lib") are translated.
     **/
    QStringList categories() const;


protected:

    /**
     * Common initialization for all members.
     **/
    void init();

    /**
     * Return 'true' if 'pkg' provides 'application()' or
     * 'application(*.desktop) and set _isApp and _isDesktopApp accordingly.
     **/
    bool checkApp( ZyppPkg pkg );

    /**
     * Return 'true' if 'name' starts with "lib" (but not "libreoffice")
     * and set _isLib accordingly.
     **/
    bool isLibPkg( const QString & name );

    /**
     * Packages that are known to be not apps based on their name:
     * Plugins, fonts, -lang (translations) etc.
     **/
    bool isKnownNonApp( const QString & name );

    /**
     * Return 'true' if 'pkg' provides 'application()'.
     **/
    bool providesApplication( ZyppPkg pkg ) const;

    /**
     * Return 'true' if 'pkg' has an RPM group tag with "Games"
     * and set _isGame accordingly.
     **/
    bool checkGame( ZyppPkg pkg, const QString & pkgName );

    /**
     * Return 'true' if 'pkg' has an RPM group tag with "Games".
     *
     * Older games on openSUSE still have that; modern games might or might not
     * have an RPM group tag at all.
     **/
    bool hasGamesRpmGroup( ZyppPkg pkg ) const;

    /**
     * Check the GUI/UI toolkit(s) and set the internal fields
     * accordingly.
     **/
    void checkToolkit( ZyppPkg pkg );

    /**
     * Fix up the game / non-game (app) category for packages that are known by
     * name
     **/
    void fixupKnownCategories        ( const QString & name );
    void fixupKnownGamesCategories   ( const QString & name );
    void fixupKnownNonGamesCategories( const QString & name );

    /**
     * Fix up used toolkits for packages that are known by name
     **/
    void fixupKnownToolkits        ( const QString & name );
    void fixupKnownGamesToolkits   ( const QString & name );
    void fixupKnownNonGamesToolkits( const QString & name );


    /**
     * Check games that are a known exception, and set their internal fields
     * accordingly.
     **/
    void checkKnownGameExceptions( const QString & pkgName );

    /**
     * Check 'capabilites' (requires or provides) for a match of 'regExp'.
     *
     * If 'ret_version' is non-null and 'regExp' is > 0, a version number in a
     * regexp subexpression (...) is returned in 'ret_version', and the highest
     * version number in 'req' is searched.
     *
     *   "libQt(\\d+)Widgets" -> "libQt5Widgets", "libQt6Widgets" -> 'true', 6
     **/
    bool hasCapability( const zypp::Capabilities & capabilities,
                        const QRegularExpression & regExp,
                        int      subMatchNo  = -1,
                        int8_t * ret_version = 0 ) const;

    /**
     * Return a string describing a toolkit and its version (if >0).
     **/
    QString toolkitWithVersion( const QString & toolkit, int version ) const;

    //
    // Data members
    //
    // This is optimized for a small memory footprint.

    bool    _isValid:1;

    bool    _isApp:1;
    bool    _isDesktopApp:1;
    bool    _isLib:1;
    bool    _isGame:1;

    // Common GUI toolkits

    bool    _usesQt:1;
    bool    _usesKde:1;
    bool    _usesGtk:1;
    bool    _usesWxWidgets:1;

    // Ancient GUI toolkits

    bool    _usesTk:1;
    bool    _usesAthena3d:1;
    bool    _usesAthena:1;

    // Low-level graphics

    bool    _usesSdl:1;
    bool    _usesCairo:1;
    bool    _usesVulkan:1;
    bool    _usesOpenGl:1;
    bool    _usesX11:1;

    // Text based

    bool    _usesTextMode:1;
    bool    _usesNCurses:1;


    // Larger members, intentionally kept separate from the booleans so the
    // compiler can pack the booleans as tightly as possible to save RAM.

    // Toolkit versions (<1 for "does not apply").
    // 7 bits value + 1 bit sign are plenty for any of them.

    int8_t  _qtMajorVersion;
    int8_t  _kdeMajorVersion;
    int8_t  _gtkMajorVersion;
    int8_t  _sdlMajorVersion;

};  // class PkgCategory


#endif // PkgCategory_h
