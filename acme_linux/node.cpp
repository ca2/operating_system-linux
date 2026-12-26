#include "platform.h"
#include "node.h"
#include "freedesktop_file_icon.h"
#include "acme/filesystem/filesystem/path_system.h"
#include "acme/filesystem/filesystem/file_context.h"
#include "file_system.h"
#include "acme/filesystem/filesystem/directory_system.h"
#include "acme/filesystem/filesystem/listing.h"
#include "acme/operating_system/summary.h"
#include "acme/platform/system.h"
#include <errno.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>


void copy(::file::path & path, const ::scoped_string & scopedstr)
{

   path = scopedstr;

}


void get_proc_self_status_memory(
int* currRealMem, int* peakRealMem,
int* currVirtMem, int* peakVirtMem);



#include "acme/prototype/collection/_generic_array.h"


#include  "acme/operating_system/ansi/_pthread.h"


//#include <sys/utsname.h>

//
//
//::user::enum_desktop _calculate_edesktop();
//::user::enum_desktop get_edesktop();


namespace acme_linux
{


   void node::node_main()
   {
      if (system()->m_bConsole)
      {
         node_implement_main();
      }
      else
      {
         on_start_system();
         system()->node_did_finish_launching();
         on_system_main();
      }
   }


   node::node()
   {

      //m_edesktop = ::user::e_operating_ambient_none;

      //m_pAcmePlatform = this;

      m_elinuxdistribution = e_linux_distribution_not_initialized;

   }


   node::~node()
   {


   }

//      void initialize_matter(::matter * pmatter)
//      {
//
//         ::matter::initialize_matter(pmatter);
//
//      }

   // Twitter Automator and Denis Lakic and UpWork contribution
// enzymes: Liveedu.tv, Twitch.tv and Mixer.com streamers and viewers
// Mummi and bilbo!!
// create call to :
   void node::install_crash_dump_reporting(const ::scoped_string & scopedstrModuleNameWithTheExeExtension)
   {

//      ::linux::registry::key k;
//
//      string strKey = "SOFTWARE\\Microsoft\\Windows\\Windows Error Reporting\\LocalDumps\\" + strModuleNameWithTheExeExtension;
//
//      if (k._open(HKEY_LOCAL_MACHINE, strKey, true))
//      {
//         ::file::path str = system()->m_pnodedir->system() / "CrashDumps" / strModuleNameWithTheExeExtension;
//         wstring wstr = str;
//         RegSetValueExW(k.m_hkey, L"DumpFolder", 0, REG_EXPAND_SZ, (unsigned char*)wstr.c_str(), unsigned int((wcslen(wstr) + 1) * sizeof(wchar_t)));
//         unsigned int dw = 10;
//         RegSetValueExW(k.m_hkey, L"DumpCount", 0, REG_DWORD, (unsigned char*)&dw, sizeof(dw));
//         dw = 2;
//         RegSetValueExW(k.m_hkey, L"DumpType", 0, REG_DWORD, (unsigned char*)&dw, sizeof(dw));
//
//      }
//
//      informationf("test01");

   }


   string node::audio_get_default_implementation_name()
   {

      return system()->implementation_name("audio", "alsa");

   }




   void node::calculate_linux_distribution()
   {

      auto lines = file_system()->lines("/etc/os-release");

      ::string strId;

      if(lines.case_insensitive_find_first_begins_eat(strId, "id="))
      {

         strId.make_lower();

         if (strId == "ubuntu")
         {

            m_elinuxdistribution = e_linux_distribution_ubuntu;

         }
         else if (strId == "manjaro" || strId == "manjarolinux")
         {

            m_elinuxdistribution = e_linux_distribution_manjaro;

         }

      }

      if(m_elinuxdistribution <= 0)
      {

         information("warning: Unknown linux distribution with id \"" + strId + "\".");

         m_elinuxdistribution = e_linux_distribution_unknown;

      }

   }


//   ::user::enum_desktop node::get_edesktop()
//   {
//
//      return ::platform::node::get_edesktop();
//
//   }


//x

//      ::user::enum_desktop node::_calculate_edesktop()
//      {
//
//         return ::_calculate_edesktop();
//
//      }

//   ::dl_iterate_phdr(__get_module_names, &patha);
//   int __get_module_names(struct dl_phdr_info * pinfo, size_t size, void *data)
//   {
//
//      auto ppatha = (::file::path_array_base *) data;
//
//      ppatha->add(pinfo->dlpi_name);
//
//      return 0;
//
//   }

   //::dl_iterate_phdr(__get_module_names, &patha);




   ::file::path_array_base node::process_identifier_modules_paths(::process_identifier processidentifier)
   {

      ::file::path_array_base patha;

      ::string strProcPidMaps;

      strProcPidMaps.formatf("/proc/%d/maps", (int) processidentifier);

      auto stra = ::transfer(directory_system()->enumerate_content(strProcPidMaps));

      patha = stra;

      return ::transfer(patha);

   }


   bool node::load_modules_diff(string_array_base& straOld, string_array_base& straNew, const ::scoped_string & scopedstrExceptDir)
   {

      return ::acme_posix::node::load_modules_diff(straOld, straNew, scopedstrExceptDir);

   }


   ::process_identifier_array node::processes_identifiers()
   {

      ::file::listing_base listing;

      listing.set_folder_listing("/proc");

      directory_system()->enumerate(listing);

      process_identifier_array processidentifiera;

      for(auto & path : listing)
      {

         ::process_identifier processidentifier;

         processidentifier = atol(path.title());

         processidentifiera.add(processidentifier);

      }

      return ::transfer(processidentifiera);

   }


   ::process_identifier_array node::module_path_processes_identifiers(const ::scoped_string & scopedstrModulePath,
                                                      bool bModuleNameIsPropertyFormatted)
   {

      return ::acme_posix::node::module_path_processes_identifiers(scopedstrModulePath, bModuleNameIsPropertyFormatted);

//         atom_array iaPid;
//
//         atom_array pids = get_pids();
//
//         string strPath;
//
//         for(auto & iCurrentPid : pids)
//         {
//
//            strPath = module_path_from_pid(iCurrentPid.as_i32());
//
//            if(strPath.case_insensitive_order(scopedstrModulePath) == 0 )
//            {
//
//               iaPid.add(iCurrentPid);
//
//            }
//
//         }
//
//         return iaPid;


   }


   ::file::path node::process_identifier_module_path(::process_identifier pid)
   {

      return ::acme_posix::node::process_identifier_module_path(pid);

   }


   string node::process_identifier_command_line(::process_identifier pid)
   {

      return ::acme_posix::node::process_identifier_command_line(pid);

   }


//   bool node::is_shared_library_busy(::process_identifier processid, const string_array_base& stra)
//   {
//
//      return ::acme_posix::node::is_shared_library_busy(processid, stra);
//
//   }
//
//
//   bool node::is_shared_library_busy(const string_array_base& stra)
//   {
//
//      return ::acme_posix::node::is_shared_library_busy(stra);
//
//   }


   bool node::process_contains_module(string& strImage, ::process_identifier processID, const ::scoped_string & scopedstrLibrary)
   {

      return ::acme_posix::node::process_contains_module(strImage, processID, scopedstrLibrary);

   }


   ::process_identifier_array node::shared_library_process(string_array_base& straProcesses, const ::scoped_string & scopedstrLibrary)
   {

      return ::acme_posix::node::shared_library_process(straProcesses, scopedstrLibrary);

   }


   bool node::is_process_running(::process_identifier pid)
   {

      return ::acme_posix::node::is_process_running(pid);

   }


   string node::get_environment_variable(const ::scoped_string & scopestrEnvironmentVariable)
   {

      return ::acme_posix::node::get_environment_variable(scopestrEnvironmentVariable);

   }


   string node::expand_environment_variables(const ::scoped_string & scopedstr)
   {

      return ::acme_posix::node::expand_environment_variables(scopedstr);

   }


   array <::serial::port_info> node::list_serial_ports()
   {

      return ::acme_posix::node::list_serial_ports();

   }


   static bool linux_spawn_opener(const ::string & strExecutablePath, const ::string_array_base & straArgs, int iProbeMs)
   {

      int pipefd[2] = {-1, -1};
      if (::pipe(pipefd) != 0)
      {
         return false;
      }

      pid_t pidHelper = ::fork();
      if (pidHelper < 0)
      {
         ::close(pipefd[0]);
         ::close(pipefd[1]);
         return false;
      }

      if (pidHelper == 0)
      {
         ::close(pipefd[0]);

         int execPipe[2] = {-1, -1};
         if (::pipe(execPipe) != 0)
         {
            unsigned char res = 0;
            if (::write(pipefd[1], &res, 1) < 0) {}
            ::close(pipefd[1]);
            ::_exit(0);
         }
         ::fcntl(execPipe[1], F_SETFD, FD_CLOEXEC);

         pid_t pidChild = ::fork();
         if (pidChild < 0)
         {
            ::close(execPipe[0]);
            ::close(execPipe[1]);
            unsigned char res = 0;
            if (::write(pipefd[1], &res, 1) < 0) {}
            ::close(pipefd[1]);
            ::_exit(0);
         }

         if (pidChild == 0)
         {
            ::close(pipefd[1]);
            ::close(execPipe[0]);
            ::setsid();

            int devnull = ::open("/dev/null", O_RDWR);
            if (devnull >= 0)
            {
               ::dup2(devnull, STDIN_FILENO);
               if (devnull > 2) ::close(devnull);
            }

            ::array < char * > argv;
            argv.add(const_cast < char * >(strExecutablePath.c_str()));
            for (::collection::index i = 0; i < straArgs.get_count(); ++i)
            {
               argv.add(const_cast < char * >(straArgs[i].c_str()));
            }
            argv.add(nullptr);

            ::execv(strExecutablePath.c_str(), argv.data());

            unsigned char err = 1;
            if (::write(execPipe[1], &err, 1) < 0) {}
            ::close(execPipe[1]);
            ::_exit(127);
         }

         ::close(execPipe[1]);
         unsigned char execErr = 0;
         ssize_t nRead = ::read(execPipe[0], &execErr, 1);
         ::close(execPipe[0]);

         unsigned char ok = 0;
         if (nRead == 0)
         {
            int status = 0;
            int waitedMs = 0;
            bool bExited = false;
            while (waitedMs < iProbeMs)
            {
               pid_t r = ::waitpid(pidChild, &status, WNOHANG);
               if (r == pidChild)
               {
                  bExited = true;
                  break;
               }
               if (r < 0)
               {
                  break;
               }
               ::usleep(25000);
               waitedMs += 25;
            }

            if (bExited)
            {
               ok = (WIFEXITED(status) && WEXITSTATUS(status) == 0) ? 1 : 0;
            }
            else
            {
               ok = 1;
            }
         }
         else
         {
            int status = 0;
            (void)::waitpid(pidChild, &status, 0);
         }

         if (::write(pipefd[1], &ok, 1) < 0) {}
         ::close(pipefd[1]);
         ::_exit(0);
      }

      ::close(pipefd[1]);
      unsigned char ok = 0;
      ssize_t n = 0;
      do
      {
         n = ::read(pipefd[0], &ok, 1);
      } while (n < 0 && errno == EINTR);
      ::close(pipefd[0]);

      int helperStatus = 0;
      while (::waitpid(pidHelper, &helperStatus, 0) < 0 && errno == EINTR) {}

      return (n == 1 && ok == 1);

   }


   static bool linux_try_open_with_launcher(node * pnode, const ::scoped_string & scopedstrLauncher, const ::string_array_base & straArgs, int iProbeMs)
   {

      ::string strPath = pnode->posix_find_executable(scopedstrLauncher);
      if (strPath.is_empty())
      {
         return false;
      }

      if (linux_spawn_opener(strPath, straArgs, iProbeMs))
      {
         pnode->information() << "acme_linux: opened URI/path via " << strPath;
         return true;
      }

      pnode->warning() << "acme_linux: launcher failed: " << strPath;
      return false;

   }


   static bool linux_open_uri_or_path(node * pnode, const ::string & strTarget, bool bInternetLink)
   {

      if (strTarget.is_empty())
      {
         return false;
      }

      // 1. Prefer GIO default URI/MIME handler (respects mimeapps.list directly,
      //    independent of DE-specific xdg-open helper packages such as qtxdg-mat on Fedora LXQt).
      if (linux_try_open_with_launcher(pnode, "gio", {"open", strTarget}, 1500))
      {
         return true;
      }

      // 2. Standard desktop openers (checking for immediate non-zero failure).
      if (linux_try_open_with_launcher(pnode, "xdg-open", {strTarget}, 1500))
      {
         return true;
      }
      if (linux_try_open_with_launcher(pnode, "qtxdg-mat", {"open", strTarget}, 1500))
      {
         return true;
      }
      if (linux_try_open_with_launcher(pnode, "kde-open", {strTarget}, 1500))
      {
         return true;
      }
      if (linux_try_open_with_launcher(pnode, "kde-open5", {strTarget}, 1500))
      {
         return true;
      }
      if (linux_try_open_with_launcher(pnode, "kioclient", {"exec", strTarget}, 1500))
      {
         return true;
      }
      if (linux_try_open_with_launcher(pnode, "exo-open", {strTarget}, 1500))
      {
         return true;
      }

      bool bHttpUrl = bInternetLink
         || strTarget.case_insensitive_begins("http://")
         || strTarget.case_insensitive_begins("https://");

      if (bHttpUrl)
      {
         // 3. $BROWSER environment variable if configured.
         ::string strEnvBrowser = pnode->get_environment_variable("BROWSER");
         strEnvBrowser.trim();
         if (strEnvBrowser.has_character())
         {
            ::string_array_base straEnvBrowsers;
            straEnvBrowsers.explode(":", strEnvBrowser);
            for (auto & strCandidate : straEnvBrowsers)
            {
               strCandidate.trim();
               if (strCandidate.has_character()
                  && linux_try_open_with_launcher(pnode, strCandidate, {strTarget}, 400))
               {
                  return true;
               }
            }
         }

         // 4. Direct installed web browser fallbacks.
         const char * browsers[] = {
            "firefox",
            "firefox-esr",
            "chromium",
            "chromium-browser",
            "google-chrome",
            "chrome",
            "brave-browser",
            "brave",
            "vivaldi",
            "falkon",
            "epiphany",
            "midori",
            "opera",
            "konqueror"
         };
         for (const char * pszBrowser : browsers)
         {
            if (linux_try_open_with_launcher(pnode, pszBrowser, {strTarget}, 400))
            {
               return true;
            }
         }
      }

      pnode->warning() << "acme_linux: could not open URI/path with any desktop opener or browser: " << strTarget;
      return false;

   }


   void node::shell_open(const ::file::path & path, const ::scoped_string & scopedstrParams, const ::file::path & pathFolder)
   {

      string str(path);

      fork([this, str]()
           {

               linux_open_uri_or_path(this, str, false);

           });

   }


   void node::open_internet_link(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrProfile, const ::scoped_string & scopedstrTarget)
   {

      ::string strUrl(scopedstrUrl);
      linux_open_uri_or_path(this, strUrl, true);

   }


   void node::open_internet_link_in_browser(const ::scoped_string & scopedstrUrl, const ::scoped_string & scopedstrBrowser, const ::scoped_string & scopedstrProfile, const ::scoped_string & scopedstrTarget)
   {

      ::string strUrl(scopedstrUrl);
      ::string strBrowser(scopedstrBrowser);
      strBrowser.trim();

      if (strBrowser.has_character())
      {
         if (linux_try_open_with_launcher(this, strBrowser, {strUrl}, 400))
         {
            return;
         }
         warning() << "acme_linux: requested browser '" << strBrowser << "' could not be launched; falling back to default URI opener.";
      }

      open_internet_link(strUrl, scopedstrProfile, scopedstrTarget);

   }


//      void node::shell_execute_async(const_char_pointer psz, const_char_pointer pszParams)
//      {
//
//         string str(scopedstr);
//
//         fork([this, str]()
//              {
//
//                 ::system("xdg-open \"" + str + "\" & ");
//
//              });
//
////         string strTarget(scopedstr);
////
////         auto psystem = system();
////
////         auto pnode = psystem->node();
////
////         pnode->node_fork([this, strTarget]()
////                          {
////
////                             string strUri = strTarget;
////
////                             if(!strUri.contains("://"))
////                             {
////
////                                strUri = "file://" + strUri;
////
////                             }
////
////                             string strError;
////
////                             int iBufferSize = 4096;
////
////                             char * pszError = strError.get_buffer(iBufferSize);
////
////                             auto psystem = system();
////
////                             auto pnode = psystem->node();
////
////                             int iBool = pnode->os_launch_uri(strUri, pszError, iBufferSize);
////
////                             strError.release_buffer();
////
////                             if(!iBool)
////                             {
////
////                                information() << "Error launching file : \"" << strUri << "\" , " << strError;
////
////                             }
////
////                          });
//
//
//      }


   bool node::set_process_priority(::enum_priority epriority)
   {

      int iPolicy = SCHED_OTHER;

      sched_param schedparam;

      schedparam.sched_priority = 0;

      get_os_priority(&iPolicy, &schedparam, epriority);

      sched_setscheduler(0, iPolicy, &schedparam);

      return true;

   }


   ::pointer <::operating_system::summary > node::operating_system_summary()
   {

      auto psummary = create_newø < ::operating_system::summary >();

      ::string strOs;

      ::string strVer;

      // freedesktop.org and systemd
      if (file_system()->exists("/etc/os-release"))
      {

         auto set = file()->get_standard_configuration("/etc/os-release");

         psummary->m_strName = set["PRETTY_NAME"];
         psummary->m_strFriendlyName = set["PRETTY_NAME"];
         psummary->m_strSystemName = set["NAME"];
         psummary->m_strSystemBranchName = set["VARIANT_ID"];
         psummary->m_strSystemReleaseName = set["VERSION"];
         psummary->m_strSystemFamilyName = set["ID_LIKE"];

         psummary->m_strAmbientName = psummary->m_strSystemBranchName;

         ::string strId = set["ID"];
         psummary->m_strSystem = strId;
         psummary->m_strSystemBranch = set["VARIANT_ID"];
         psummary->m_strSystemRelease = set["VERSION_ID"];
         psummary->m_strSystemFamily = set["ID_LIKE"];

         psummary->m_strAmbient = psummary->m_strAmbientName;

         psummary->m_strSystemName = set["NAME"];
         psummary->m_strSystemReleaseName = set["VERSION"];

         if(psummary->m_strSystemName.is_empty())
         {

            psummary->m_strSystemName = psummary->m_strSystem;

         }

         if(psummary->m_strSystemReleaseName.is_empty())
         {

            psummary->m_strSystemReleaseName = psummary->m_strSystemRelease;

         }

         if(psummary->m_strName.is_empty())
         {

            psummary->m_strName = psummary->m_strSystemName;

            if(psummary->m_strSystemReleaseName.has_character())
            {

               psummary->m_strName += " " + psummary->m_strSystemReleaseName;

            }

         }

         psummary->m_strSystem.make_lower();
         psummary->m_strSystemBranch.make_lower();
         psummary->m_strAmbient.make_lower();
         psummary->m_strSystemRelease.make_lower();
         psummary->m_strSystemFamily.make_lower();

         if (psummary->m_strSystemFamily.case_insensitive_equals("arch"))
         {

            auto setArch = file()->get_standard_configuration("/etc/lsb-release");

            psummary->m_strSystemRelease = setArch["DISTRIB_RELEASE"];
            psummary->m_strSystemRelease.make_lower();

            if(psummary->m_strSystem.case_insensitive_equals("manjaro"))
            {

               auto dot = psummary->m_strSystemRelease.find('.');

               if(dot)
               {

                  psummary->m_strSystemRelease.truncate(dot);

               }

            }

         }
         else if(psummary->m_strSystem.case_insensitive_equals("opensuse-tumbleweed") && psummary->m_strSystemRelease.length() > 4)
         {

            //printf("This is a openSUSE Tumbleweed System...\n");
            //printf("Gonna tweak a bit the version :-)...\n");
            //pszVersion[4] = '\0';
            //printf("There it is ___new version : %s\n", pszVersion);
            psummary->m_strSystemRelease.truncate(4);

         }

      }
      else if (this->has_posix_shell_command("lsb_release"))
      {

         //         }
         //      elif
         //      type lsb_release >/dev / null
         //      2 > &1;
         //      then

         //# linuxbase.org

         strOs = this->get_posix_shell_command_output("lsb_release -si");
         strVer = this->get_posix_shell_command_output("lsb_release -sr");

         strOs.make_lower();
         strVer.make_lower();

      }
      else if (file_system()->exists("/etc/lsb-release"))
      {

         //# For some versions of Debian/Ubuntu without lsb_release command
         auto set = file()->get_standard_configuration("/etc/lsb-release");
         //./ etc / lsb - release

         strOs = set["DISTRIB_ID"];
         strVer = set["DISTRIB_RELEASE"];
         strOs.make_lower();
         strVer.make_lower();


      }
      else if (file_system()->exists("/etc/debian_version"))
      {

         //      elif[-f / etc / debian_version];
         //      then
         //
         //# Older Debian/Ubuntu/etc.

         strOs = "Debian";
         strVer = file_system()->as_string("/etc/debian_version");
         strOs.make_lower();
         strVer.make_lower();


      }
      else if (file_system()->exists("/etc/SuSe-release"))
      {
         //      elif[-f / etc / SuSe - release];
         //      then
         //
         //# Older SuSE/etc.
         //
         //              ...
      }

      else if (file_system()->exists("/etc/redhat-release"))
      {


         //      }              elif[-f / etc / redhat - release];
         //      then
         //
         //# Older Red Hat, CentOS, etc.
         //
         //              ...

      }
      else
      {

         //struct utsname utsname;

         //if (!uname(&utsname))
         {
            // # Fall back to uname, e.g. "Linux <version>", also works for BSD, etc.
           // strOs = utsname.sysname;
            strOs = _uname_system();
            //strVer = utsname.release;
            strVer = _uname_release();
         }
         //strOs = this->get_posix_shell_command_output("uname -s");
         //strVer = this->get_posix_shell_command_output("uname -r");

      }

      if (psummary->m_strSystemFamily.is_empty())
      {

         psummary->m_strSystemFamily = psummary->m_strSystem;

      }

      if (psummary->m_strSystem.case_insensitive_equals("ubuntu"))
      {

         psummary->m_strSystemFamily = "debian";

      }
      else if (psummary->m_strSystem.case_insensitive_equals("debian"))
      {

         psummary->m_strSystemFamily = "debian";

      }
      else if (psummary->m_strSystem.case_insensitive_equals("linuxmint"))
      {

         psummary->m_strSystemFamily = "debian";

      }
      else if (psummary->m_strSystem.case_insensitive_equals("opensuse-tumbleweed"))
      {

         psummary->m_strSystemFamily = "zypper";

      }
      else if (psummary->m_strSystem.case_insensitive_equals("opensuse-leap"))
      {

         psummary->m_strSystemFamily = "zypper";

      }

      if (psummary->m_strSystem.case_insensitive_equals("fedora"))
      {

         if (psummary->m_strSystemBranch.case_insensitive_equals("workstation"))
         {

            psummary->m_strAmbient = "gnome";

         }

      }

      // if (psummary->m_strSystem.case_insensitive_equals("ubuntu"))
      // {
      //
      //    psummary->m_strAmbient = "gnome";
      //
      // }
      //::string strLowerCaseCurrentDesktop;

      if (psummary->m_strAmbient.is_empty())
      {

         ///# echo "DESKTOP_ENVIRONMENT is empty here"

         //if (psummary->m_strSystemFamily.case_insensitive_equals("debian")
         //    || psummary->m_strSystemFamily.case_insensitive_equals("zypper")
         //    || psummary->m_strSystemFamily.case_insensitive_equals("arch"))
         {
            //      if [ "$__OPERATING_SYSTEM_FAMILY" = "debian" ] || [ "$__OPERATING_SYSTEM_FAMILY" = "zypper" ] || [ "$__OPERATING_SYSTEM_FAMILY" = "arch" ];
            //      then

            //# echo "DISTRO_FAMILY is debian, zypper or arch"

            auto strLowerCaseCurrentDesktop = this->get_environment_variable("XDG_CURRENT_DESKTOP").lowered();

            //# echo "lower case xdg_current_desktop is $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP"
            if (strLowerCaseCurrentDesktop.equals("gnome"))
            {
               //      if contains
               //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
               //      "gnome";
               //      then
               //
               //# echo "lower case xdg_current_desktop contains gnome"

               psummary->m_strAmbient = "gnome";

            }
            else if (strLowerCaseCurrentDesktop.equals("kde"))
            {
               //      elif
               //      contains
               //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
               //      "kde";
               //      then
               //
               //# echo "lower case xdg_current_desktop contains gnome"

               psummary->m_strAmbient = "kde";

            }
            else if (strLowerCaseCurrentDesktop.equals("xfce"))
            {
               //      elif
               //      contains
               //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
               //      "kde";
               //      then
               //
               //# echo "lower case xdg_current_desktop contains gnome"

               psummary->m_strAmbient = "xfce";

            }
            else if (strLowerCaseCurrentDesktop.equals("lxde"))
            {
               //      elif
               //      contains
               //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
               //      "lxde";
               //      then
               //
               //# echo "lower case xdg_current_desktop contains lxde"

               psummary->m_strAmbient = "lxde";

            }
            else if (strLowerCaseCurrentDesktop.equals("lxqt"))
            {
               //      elif
               //      contains
               //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
               //      "lxde";
               //      then
               //
               //# echo "lower case xdg_current_desktop contains lxde"

               psummary->m_strAmbient = "lxqt";

            }
            else if (strLowerCaseCurrentDesktop.equals("mate"))
            {

               psummary->m_strAmbient = "mate";

            }
            else if (strLowerCaseCurrentDesktop.equals("x-cinnamon"))
            {
               //      elif
               //      contains
               //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
               //      "lxde";
               //      then
               //
               //# echo "lower case xdg_current_desktop contains lxde"

               psummary->m_strAmbient = "x-cinnamon";

            }
            else if (strLowerCaseCurrentDesktop.contains("labwc"))
            {
               //      elif
               //      contains
               //      $__SYSTEM_LOWER_CASE_CURRENT_DESKTOP
               //      "lxde";
               //      then
               //
               //# echo "lower case xdg_current_desktop contains lxde"

               psummary->m_strAmbient = "gnome";

            }

         }

      }

      if (psummary->m_strSystemBranch.is_empty())
      {

         // if (psummary->m_strSystemFamily.case_insensitive_equals("debian"))
         // {
         //
         //    psummary->m_strSystemBranch = psummary->m_strAmbient;
         //
         // }
         // else if (psummary->m_strSystemFamily.case_insensitive_equals("zypper"))
         // {
         //
         //    psummary->m_strSystemBranch = psummary->m_strAmbient;
         //
         // }
         // else if (psummary->m_strSystemFamily.case_insensitive_equals("arch"))
         // {
         //
         //    psummary->m_strSystemBranch = psummary->m_strAmbient;
         //
         // }

         psummary->m_strSystemBranch = psummary->m_strAmbient;

      }

      if (psummary->m_strSystem.case_insensitive_equals("ubuntu"))
      {

         if (psummary->m_strAmbient.case_insensitive_equals("kde"))
         {

            psummary->m_strSystemAmbientReleaseArchitecture = "kubuntu/" + psummary->m_strSystemRelease;

         }
         else if (psummary->m_strAmbient.case_insensitive_equals("xfce"))
         {

            psummary->m_strSystemAmbientReleaseArchitecture = "xubuntu/" + psummary->m_strSystemRelease;

         }
         else if (psummary->m_strAmbient.case_insensitive_equals("lxde")
            || psummary->m_strAmbient.case_insensitive_equals("lxqt"))
         {

            psummary->m_strSystemAmbientReleaseArchitecture = "lubuntu/" + psummary->m_strSystemRelease;

         }
         else
         {

            psummary->m_strSystemAmbientReleaseArchitecture = psummary-> m_strSystem + "/" +psummary-> m_strSystemRelease;
         }

      }
      else
      {

         psummary->m_strSystemAmbientReleaseArchitecture = psummary->m_strSystem + "/" + psummary->m_strSystemBranch + "/" + psummary->m_strSystemRelease;

      }


      if (psummary->m_strSystemFamily == "debian")
      {

         psummary->m_strSudoInstall = "sudo apt -y install";
         psummary->m_strStandardPackageFileExtension = "deb";
         psummary->m_strPackagePlatform = "amd64";

      }
      else if (psummary->m_strSystemFamily == "fedora")
      {

         psummary->m_strSudoInstall = "sudo dnf -y install";
         psummary->m_strStandardPackageFileExtension = "rpm";
         psummary->m_strPackagePlatform = "x86_64";

      }
      else if (psummary->m_strSystemFamily == "zypper")
      {

         psummary->m_strSudoInstall = "sudo zypper --non-interactive install";
         psummary->m_strStandardPackageFileExtension = "rpm";
         psummary->m_strPackagePlatform = "x86_64";

      }
      else if (psummary->m_strSystemFamily == "arch")
      {

         psummary->m_strSudoInstall = "sudo pacman -S";
         //psummary->m_strStandardPackageFileExtension = "rpm";
         psummary->m_strPackagePlatform = "x86_64";

      }

      if (psummary->m_strAmbient == "kde")
      {

         psummary->m_strTerminal = "konsole";

      }
      else
      {

         psummary->m_strTerminal = "gnome-terminal";

      }

      ::string strSystemArchitecture = this->get_posix_shell_command_output("uname -m");

      strSystemArchitecture.trim();

      psummary->m_strSystemArchitecture = strSystemArchitecture;

      psummary->m_strSystemAmbientReleaseArchitecture = psummary->m_strSystemAmbientReleaseArchitecture +
         "/" + psummary->m_strSystemArchitecture;

      psummary->m_strSystemAmbientReleaseArchitecture.trim("/");

      //psummary->m_strSystemUnderscore = psummary->m_strSystemAmbientRelease;

//      psummary->m_strSlashedIntegration = psummary->m_strSlashedStore;

      //psummary->m_strSystemUnderscore.find_replace("/", "_");

      ::string strRelease = psummary->m_strSystemRelease;

      ::string_array_base straRelease;

      straRelease.explode(".", strRelease);

      if (straRelease.get_size() >= 1)
      {

         psummary->m_iMajor = ::as_i32(straRelease[0]);

         if (straRelease.get_size() >= 2)
         {

            psummary->m_iMinor = ::as_i32(straRelease[1]);

         }

      }

      ::string_array_base straPrefixPaths;

      ::file::path pathToolFolderBin;

      ::file::path pathToolFolder = path_system()->tool_folder_path();

      if (pathToolFolder.has_character())
      {

         pathToolFolderBin = path_system()->tool_folder_path() / "bin";

      }

      bool bToolPosixBinFolder = true;

      ::file::path pathToolPosixBinFolder;

      if (bToolPosixBinFolder)
      {

         pathToolPosixBinFolder = pathToolFolder / "posix/bin";

      }

      bool bToolBinArchFolder = true;

      ::file::path pathToolBinArchFolder;

      if (bToolBinArchFolder)
      {

         pathToolBinArchFolder = pathToolFolder / "bin" / strSystemArchitecture;

      }

      ::file::path pathHomeCodeOperatingSystemBin;

      ::file::path pathHome = directory_system()->home();

      if (pathHome.has_character())
      {

         pathHomeCodeOperatingSystemBin = pathHome / "code/operating_system" / "bin";

      }

      ::string strPath = get_environment_variable("PATH");

      ::string straPath;

      straPath.explode(":", strPath);

      if (pathToolBinArchFolder.has_character())
      {

         if (!straPath.contains(pathToolBinArchFolder))
         {

            straPrefixPaths.add(pathToolBinArchFolder);

         }

      }

      if (pathToolFolderBin.has_character())
      {

         if (!straPath.contains(pathToolFolderBin))
         {

            straPrefixPaths.add(pathToolFolderBin);

         }

      }

      if (pathToolPosixBinFolder.has_character())
      {

         if (!straPath.contains(pathToolPosixBinFolder))
         {

            straPrefixPaths.add(pathToolPosixBinFolder);

         }

      }

      if (pathHomeCodeOperatingSystemBin.has_character())
      {

         if (!straPath.contains(pathHomeCodeOperatingSystemBin))
         {

            straPrefixPaths.add(pathHomeCodeOperatingSystemBin);

         }

      }

      if (straPrefixPaths.has_element())
      {

         auto strPathPrefix = straPrefixPaths.implode(":");

         psummary->m_strPathPrefix = strPathPrefix;

      }

      return psummary;

   }



   ::enum_linux_distribution node::get_linux_distribution() const
   {

      if (m_elinuxdistribution == e_linux_distribution_not_initialized)
      {

         ((node *)this)->calculate_linux_distribution();

      }

      return m_elinuxdistribution;

   }


//   void node::calculate_linux_distribution()
//   {
//
//      //return ::success;
//
//   }


   ::file::path node::get_default_base_integration_folder()
   {

      return directory_system()->home() / "integration/_____";

   }






   ::string node::default_component_implementation(const ::scoped_string & scopedstrComponentName)
   {

#if defined(CUBE)

      return "command_line";

#else

      if(scopedstrComponentName == "nano_archive")
      {

         return "libarchive";

      }
      else if(scopedstrComponentName == "nano_graphics")
      {

         return "cairo";

      }
      else if(scopedstrComponentName == "nano_http")
      {

#ifdef LINUX

         return "libcurl";

#elif defined(WINDOWS_DESKTOP)

         return "wininet";

#endif

      }
//       else if(scopedstrComponentName == "nano_user")
//       {
//
//          ::string strToolkit = ::windowing::get_user_toolkit_id();
//
//          return strToolkit;
//
// // #ifdef LINUX
// //
// //          auto edesktop = this->get_edesktop();
// //
// //          if(edesktop & user::e_operating_ambient_kde)
// //          {
// //
// //             return "kde5";
// //
// //          }
// //          else
// //          {
// //
// // #if HAS_GTK4
// //
// //             return "gtk4";
// //
// // #else
// //
// //             return "gtk3";
// //
// // #endif
//
// //         }
//
//          // auto ewindowing = ::windowing::get_ewindowing();
//          //
//          // if(ewindowing == ::windowing::e_windowing_wayland)
//          // {
//          //    return "wayland";
//          // }
//          // else if(ewindowing == ::windowing::e_windowing_xcb)
//          // {
//          //    return "xcb";
//          // }
//          // else
//          // {
//          //
//          //    return "x11";
//          //
//          // }
//
// // #elif defined(WINDOWS_DESKTOP)
// //
// //          return "win32";
// //
// // #endif
//
//       }
      else if(scopedstrComponentName == "nano_idn")
      {

         return "libidn";

      }

      return {};

#endif

   }


   memsize node::get_current_memory_usage()
   {

      int currRealMem = 0;

      get_proc_self_status_memory(&currRealMem, nullptr, nullptr, nullptr);

      return currRealMem;

   }


   ::string node::get_file_icon_path(const ::scoped_string & scopedstrPath, ::i32 iSize)
   {

      ::string strPath = ::acme_posix::node::get_file_icon_path(scopedstrPath, iSize);

      if (strPath.has_character())
      {

         return strPath;

      }

      return freedesktop_file_icon_path(scopedstrPath, iSize);

   }


} // namespace acme_linux



