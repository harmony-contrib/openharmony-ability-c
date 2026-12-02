// SPDX-License-Identifier: MIT OR Apache-2.0
import { NativeAbility } from "@ohos-rs/ability";
import window from "@ohos.window";

export default class EntryAbility extends NativeAbility {
  public moduleName: string[] = ["sdl3_example"];
  public defaultPage: boolean = false;

  protected override async loadWindowStageContent(stage: window.WindowStage): Promise<void> {
    await stage.loadContent("pages/Index");
  }
}
