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


#ifndef SimpleDesktopParser_h
#define SimpleDesktopParser_h

#include <QString>

class QSettings;


/**
 * Very simple parser for desktop files.
 *
 * This uses QSettings for .ini file parsing, so it has some limitations;
 * for example, a comma in a value might throw it off track.
 **/
class SimpleDesktopParser
{
public:

    /**
     * Constructor.
     **/
    SimpleDesktopParser();

    /**
     * Destructor.
     **/
    ~SimpleDesktopParser();

    /**
     * Parse .desktop file 'filename'.
     **/
    void parse( const QString & filename );

    /**
     * Return the "Name" field from the last parsed .desktop file.
     * This tries to get a translated version based on the $LANG
     * environment variable: For German ("de_DE.utf8"), it tries
     *
     *   Name[de_DE]
     *   Name[de]
     *   Name
     **/
    QString name() const { return _name; }

    /**
     * Return the "Icon" field from the last parsed .desktop file.
     **/
    QString iconName() const { return _iconName; }

    /**
     * Check if the last parse was successful, and if both name() and
     * iconName() return a non-empty value.
     **/
    bool ok() const;

    /**
     * Clear all previous content.
     **/
    void clear();


protected:

    /**
     * Initialize the _lang... members from the $LANG environment variable.
     **/
    void initLang();

    /**
     * Get a value for 'key' as QString from 'settings'.
     **/
    QString getVal( const QSettings & settings, const QString & key ) const;


    // Data members

    bool    _ok;
    QString _name;
    QString _iconName;

    QString _lang;
    QString _langWithCountry;
};



#endif // SimpleDesktopParser_h
