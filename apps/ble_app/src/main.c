#include "host/ble_gap.h"
#include "host/ble_hs.h"
#include "host/ble_hs_id.h"
#include "host/ble_ibeacon.h"
#include "nimble/ble.h"
#include "os/os.h"
#include "sysinit/sysinit.h"

/**
 * Depending on the type of package, there are different
 * compilation rules for this directory.  This comment applies
 * to packages of type "app."  For other types of packages,
 * please view the documentation at http://mynewt.apache.org/.
 *
 * Put source files in this directory.  All files that have a *.c
 * ending are recursively compiled in the src/ directory and its
 * descendants.  The exception here is the arch/ directory, which
 * is ignored in the default compilation.
 *
 * The arch/<your-arch>/ directories are manually added and
 * recursively compiled for all files that end with either *.c
 * or *.a.  Any directories in arch/ that don't match the
 * architecture being compiled are not compiled.
 *
 * Architecture is set by the BSP/MCU combination.
 */

static void ble_app_set_addr(void) {
  ble_addr_t addr;
  ble_hs_id_gen_rnd(1, &addr);
  ble_hs_id_set_rnd(addr.val);
}

static void ble_app_advertise(void) {
  struct ble_gap_adv_params adv_params;
  uint8_t uuid128[16];
  int rc;

  memset(uuid128, 0x11, sizeof uuid128);
  rc = ble_ibeacon_set_adv_data(uuid128, 2, 10, 0);
  assert(rc == 0);

  adv_params = (struct ble_gap_adv_params){0};
  rc = ble_gap_adv_start(BLE_OWN_ADDR_RANDOM, NULL, BLE_HS_FOREVER, &adv_params,
                         NULL, NULL);
  assert(rc == 0);
}

static void ble_app_on_sync(void) {
  ble_app_set_addr();
  ble_app_advertise();
}

int main(int argc, char **argv) {
  /* Perform some extra setup if we're running in the simulator. */
#ifdef ARCH_sim
  mcu_sim_parse_args(argc, argv);
#endif

  /* Initialize all packages. */
  sysinit();

  ble_hs_cfg.sync_cb = ble_app_on_sync;

  /* As the last thing, process events from default event queue. */
  while (1) {
    os_eventq_run(os_eventq_dflt_get());
  }

  return 0;
}
