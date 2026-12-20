//
// Created by camilo on 21/01/2021. <33TBS!!
//

//
// Created by camilo on 21/01/2021. <3-<3ThomasBS!!
//
#pragma once


#include "aura_linux/node.h"


namespace node_linux
{


   class CLASS_DECL_NODE_LINUX node :
      virtual public ::aura_linux::node
   {
   public:


      node();
      ~node() override;


      void initialize(::particle * pparticle) override;

      void node_main() override;
      void on_start_system() override;

      bool defer_windowing_post(const ::procedure & procedure) override;


      string get_user_name();


      //virtual bool _os_calc_app_dark_mode() override;

      //virtual bool _os_calc_system_dark_mode() override;

      //virtual ::color::color get_default_color(unsigned long long u) override;

      //virtual void set_console_colors(unsigned int dwScreenColors, unsigned int dwPopupColors, unsigned int dwWindowAlpha) override;

      //virtual ::e_status set_system_dark_mode1(bool bSet = true);

      //virtual ::e_status set_app_dark_mode1(bool bSet = true);

      //virtual double get_time_zone() override;

      //virtual ::e_status get_system_time(system_time_t * psystemtime) override;

      //void open_folder(::file::path & pathFolder) override;

      //virtual ::e_status register_dll(const ::file::path & pathDll) override;

      //virtual ::e_status start() override;


   };


} // namespace aura_linux



