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


#ifndef YQPkgRepoFilterView_h
#define YQPkgRepoFilterView_h

#include "YQPkgSecondaryFilterView.h"

class QLayout;
class QPushButton;
class QWidget;
class YQPkgRepoList;


class YQPkgRepoFilterView : public YQPkgSecondaryFilterView
{
    Q_OBJECT

public:

    /**
     * Constructor
     **/
    YQPkgRepoFilterView( QWidget * parent );

    /**
     * Destructor
     **/
    virtual ~YQPkgRepoFilterView();

    /**
     * Current selected repository, or 0 if nothing is selected
     **/
    zypp::Repository selectedRepo() const;


signals:

    /**
     * Set all packages in the current package list to status "Protected"
     * where this is possible (i.e. all that are currently installed).
     *
     * This is the same as context menu "All in this list" -> "protected".
     **/
    void protectAll();

    /**
     * Set all packages in the current package list to status "Keep"
     * where this is possible (i.e. all that are currently installed).
     *
     * This is the same as context menu "All in this list" -> "Keep".
     **/
    void unProtectAll();


protected:

    /**
     * The actual filter method: Find the packages that belong to this repo.
     **/
    virtual void primaryFilter();

    void layoutPrimaryFilter();
    void layoutButtons();


    // Data members

    QWidget       * _primaryFilterPane;
    QVBoxLayout   * _outerLayout;
    YQPkgRepoList * _repoList;
    QPushButton   * _protectAllButton;
    QPushButton   * _unProtectAllButton;
};



#endif // ifndef YQPkgRepoFilterView_h
