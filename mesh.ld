SECTIONS
{
  .tb_mesh_settings : ALIGN(4)
  {
    _settings_handler_static_start = .;
    KEEP(*(SORT(settings_handler_static*)))
    _settings_handler_static_end = .;
  }

  .tb_mesh_hb : ALIGN(4)
  {
    _bt_mesh_hb_cb_start = .;
    KEEP(*(SORT(bt_mesh_hb_cb*)))
    _bt_mesh_hb_cb_end = .;
  }

  .tb_mesh_beacon : ALIGN(4)
  {
    _bt_mesh_beacon_cb_start = .;
    KEEP(*(SORT(bt_mesh_beacon_cb*)))
    _bt_mesh_beacon_cb_end = .;
  }

  .tb_mesh_subnet : ALIGN(4)
  {
    _bt_mesh_subnet_cb_start = .;
    KEEP(*(SORT(bt_mesh_subnet_cb*)))
    _bt_mesh_subnet_cb_end = .;
  }

  .tb_mesh_app_key : ALIGN(4)
  {
    _bt_mesh_app_key_cb_start = .;
    KEEP(*(SORT(bt_mesh_app_key_cb*)))
    _bt_mesh_app_key_cb_end = .;
  }
}
INSERT AFTER .flash.rodata
