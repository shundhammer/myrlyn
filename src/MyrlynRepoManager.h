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


#ifndef MyrlynRepoManager_h
#define MyrlynRepoManager_h

#include <list>
#include <memory>

#include <zypp/ZYpp.h>
#include <zypp/RepoManager.h>
#include <zypp/RepoInfo.h>

#include "YQZypp.h"


using RepoManager_Ptr = std::shared_ptr<zypp::RepoManager>;
typedef std::list<ZyppRepoInfo> RepoInfoList;


/**
 * Handler for zypp Repos on the Myrlyn side
 **/
class MyrlynRepoManager: public QObject
{
    Q_OBJECT

public:
    /**
     * Constructor
     **/
    MyrlynRepoManager();

    /**
     * Destructor
     **/
    virtual ~MyrlynRepoManager();

    /**
     * Connect to the package manager (libzypp).
     *
     * This will do several attempts with some seconds of waiting between
     * them. This will throw if a connection cannot be established, for example
     * because the package manager is already busy in another window.
     **/
    void zyppConnect( int attempts    = 3,
                      int waitSeconds = 2 );

    /**
     * Initialize the target (the installed system): Add it as a repos
     * ("@System") and load its resovables (packages, patterns etc.) from its
     * RPMDB.
     **/
    void initTarget();

    /**
     * Check the repos' GPG keys and warn about any expired keys or keys that
     * are about to expire soon.
     **/
    void checkGpgKeys();

    /**
     * Attach the active repos and load their resolvables.
     **/
    void attachRepos();

    /**
     * Return the connection to zypp.
     * The first call will establish the connection.
     *
     * Once a connection exists, you can simply use
     *
     *   zypp::getZYpp()
     *
     * (notice the capital 'Y'!).
     **/
    zypp::ZYpp::Ptr zyppPtr();

    /**
     * Return the zypp repo manager. The first call will create it.
     **/
    RepoManager_Ptr repoManager();

    /**
     * Return 'true' if there were any repos that failed to refresh.
     **/
    bool haveFailedRepos() const { return ! _failedRepos.empty(); }


signals:

    /**
     * Emitted when an enabled repo was found.
     **/
    void foundRepo( const ZyppRepoInfo & repo );

    /**
     * Emitted when refreshing a repo starts.
     **/
    void refreshRepoStart( const ZyppRepoInfo & repo );

    /**
     * Emitted when refreshing a repo is done.
     **/
    void refreshRepoDone( const ZyppRepoInfo & repo );

    /**
     * Emitted when refreshing a repo failed.
     **/
    void refreshRepoError( const ZyppRepoInfo & repo );


protected:

    /**
     * Try to connect to the package manager (libzypp) and return the new zypp
     * ptr. Throw if this wasn't successful after 'attempts' number of attempts
     * with 'waitSeconds' waiting time between them.
     **/
    zypp::ZYpp::Ptr zyppConnectInternal( int attempts    = 3,
                                         int waitSeconds = 2 );

    /**
     * Shut down all the zypp objects that we created in the correct order.
     **/
    void shutdownZypp();

    /**
     * Initialize the zypp locale from the locale environment variables.
     **/
    void initZyppLocale();

    /**
     * Find the enabled repos from the zypp repo manager and put them into
     * _repos.
     **/
    void findEnabledRepos();

    /**
     * Refresh the enabled repos if needed.
     * This is skipped for non-privileged users.
     **/
    void refreshRepos();

    /**
     * Load the resolvables from the enabled repos.
     **/
    void loadRepos();

    /**
     * Notify the user to run 'zypper refresh' in a warning pop-up and on stderr.
     * This does not exit.
     **/
    void notifyUserToRunZypperRefresh() const;

    /**
     * Show a popup dialog with the names of repos that failed to refresh.
     * Do nothing if there weren't any.
     **/
    void showFailedRepos() const;

    /**
     * Handle an expired GPG key: Inform the user, and if confirmed, delete it.
     **/
    void handleExpiredGpgKey( const zypp::PublicKey & key );

    /**
     * Delete a GPG key from the key ring and from the RPM database.
     **/
    void deleteGpgKey( const zypp::PublicKey & key );

    /**
     * Return 'true' if the name of the specified key contains the value of the
     * $MYRLYN_DEL_KEY environment variable.
     *
     * This is meant mostly for debugging:
     *
     *   MYRLYN_DEL_KEY=PackMan  sudo -E myrlyn
     **/
    bool keyMatchesDelKeyEnvVar( const zypp::PublicKey & key ) const;

    /**
     * Open a dialog to confirm deleting an expired GPG key.
     * Return 'true' if the user confirms, 'false' if not.
     **/
    bool confirmExpiredGpgKey( const zypp::PublicKey & key ) const;

    /**
     * Check if this is one of the known "zombie" GPG keys that keep coming
     * back from the repo after deleting, and are still expired.
     **/
    bool isKnownZombieGpgKey( const zypp::PublicKey & key ) const;


    //
    // Data members
    //

    zypp::ZYpp::Ptr _zypp_ptr;
    RepoManager_Ptr _repo_manager_ptr;
    RepoInfoList    _repos;
    RepoInfoList    _failedRepos;
    bool            _cacheDirty;
};

#endif // MyrlynRepoManager_h
