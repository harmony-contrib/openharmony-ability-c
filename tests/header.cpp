/* SPDX-License-Identifier: MIT OR Apache-2.0 */
// The public C interface must also parse in C++20 (where "requires" is a keyword).
#include "oh_ability.h"
#include "oh_ability_camera.h"
#include "oh_ability_video.h"

int main() {
    OHAbility_Plugin plugin{};
    plugin.required_contexts = OH_ABILITY_CONTEXT_ABILITY;
    return plugin.execution == OH_ABILITY_PLUGIN_ASYNC ? 0 : 1;
}
