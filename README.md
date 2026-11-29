# ZMK Position Alias Behavior

`&pal N` invokes the binding at key position `N` in the active ZMK keymap.

This is useful with `zmk,input-processor-behaviors`: press and release events can activate keymap positions instead of hardcoding a behavior in the input processor. The aliased position is raised as a `zmk_position_state_changed` event, so combos and other listeners see it. The usual ZMK layer, transparent, and opaque handling is preserved.

## Installation

Include this project on your ZMK's west manifest in `config/west.yml`:

```diff
  [...]
  remotes:
+    - name: badjeff
+      url-base: https://github.com/badjeff
  projects:
+    - name: zmk-behavior-position-alias
+      remote: badjeff
+      revision: main
  [...]
```

## Usage

Include the behavior node once in your keymap, then reference it with a key position:

```c
#include <behaviors/position_alias.dtsi>
```

```dts
input_keys: input_keys {
        compatible = "zmk,input-processor-behaviors";
        #input-processor-cells = <0>;
        codes = <INPUT_BTN_0 INPUT_BTN_1>;
        bindings = <&pal 0 &pal 1>;
};

keymap {
        compatible = "zmk,keymap";
        default_layer {
                bindings = < &mkp LCLK  &mkp RCLK >;
        };
};
```
