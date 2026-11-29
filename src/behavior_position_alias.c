/*
 * Copyright (c) 2026 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 */

 #define DT_DRV_COMPAT zmk_behavior_position_alias

#include <zephyr/device.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/matrix.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static int behavior_position_alias_init(const struct device *dev) { return 0; }

static int invoke_key_position(struct zmk_behavior_binding *binding,
                               struct zmk_behavior_binding_event event, bool pressed) {
    struct zmk_position_state_changed pos_ev = {
        .position = binding->param1,
        .state = pressed,
        .timestamp = event.timestamp,
        .source = ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL,
    };

    if (pos_ev.position >= ZMK_KEYMAP_LEN) {
        LOG_WRN("Invalid key position %u", pos_ev.position);
        return -EINVAL;
    }

#if IS_ENABLED(CONFIG_ZMK_SPLIT)
    pos_ev.source = event.source;
#endif

    return raise_zmk_position_state_changed(pos_ev);
}

static int on_position_alias_binding_pressed(struct zmk_behavior_binding *binding,
                                             struct zmk_behavior_binding_event event) {
    return invoke_key_position(binding, event, true);
}

static int on_position_alias_binding_released(struct zmk_behavior_binding *binding,
                                              struct zmk_behavior_binding_event event) {
    return invoke_key_position(binding, event, false);
}

static const struct behavior_driver_api behavior_position_alias_driver_api = {
    .locality = BEHAVIOR_LOCALITY_CENTRAL,
    .binding_pressed = on_position_alias_binding_pressed,
    .binding_released = on_position_alias_binding_released,
};

#define POSITION_ALIAS_INST(n)                                                              \
    BEHAVIOR_DT_INST_DEFINE(n, behavior_position_alias_init, NULL, NULL, NULL, POST_KERNEL, \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,                            \
                            &behavior_position_alias_driver_api);

DT_INST_FOREACH_STATUS_OKAY(POSITION_ALIAS_INST)
