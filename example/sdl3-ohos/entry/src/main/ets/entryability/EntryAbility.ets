import { AbilityConstant, ConfigurationConstant, Want } from "@kit.AbilityKit";
import { hilog } from "@kit.PerformanceAnalysisKit";
import { UIContext, window } from "@kit.ArkUI";
import { NativeAbility } from "@ohos-rs/ability";
import { abilityAccessCtrl } from "@kit.AbilityKit";
import { i18n } from "@kit.LocalizationKit";
import { pointer } from "@kit.InputKit";
import { inputMethod } from "@kit.IMEKit";
import testNapi, { SdlPointer } from "libentry.so";

class ScopedPointer implements SdlPointer {
  private uiContext: UIContext;
  constructor(uiContext: UIContext) {
    this.uiContext = uiContext;
  }
  setPointerVisibleSync(visible: boolean): void {
    this.uiContext.runScopedTask(() => pointer.setPointerVisibleSync(visible));
  }
  isPointerVisibleSync(): boolean {
    let visible = false;
    this.uiContext.runScopedTask(() => {
      visible = pointer.isPointerVisibleSync();
    });
    return visible;
  }
}

const DOMAIN = 0x0000;

export default class EntryAbility extends NativeAbility {
  public moduleName: string = "entry";
  public defaultPage: boolean = false;
  onCreate(want: Want, launchParam: AbilityConstant.LaunchParam): void {
    super.onCreate(want, launchParam);
    hilog.info(DOMAIN, "testTag", "%{public}s", "Ability onCreate");
  }

  async onDestroy(): Promise<void> {
    await super.onDestroy();
    hilog.info(DOMAIN, "testTag", "%{public}s", "Ability onDestroy");
  }

  protected override async loadWindowStageContent(windowStage: window.WindowStage): Promise<void> {
    const manager = abilityAccessCtrl.createAtManager();
    if (testNapi.getSampleName() === "recording") {
      await manager.requestPermissionsFromUser(this.context, ["ohos.permission.MICROPHONE"]);
    }
    const mainWindow = windowStage.getMainWindowSync();
    await windowStage.loadContent("pages/Index");
    const cursor: SdlPointer = new ScopedPointer(mainWindow.getUIContext());
    testNapi.configureSdl(
      this,
      manager,
      i18n.System,
      cursor,
      inputMethod.getController(),
      mainWindow,
    );
    this.context
      .getApplicationContext()
      .setColorMode(ConfigurationConstant.ColorMode.COLOR_MODE_NOT_SET);
  }

  onWindowStageDestroy(): void {
    super.onWindowStageDestroy();
    // Main window is destroyed, release UI related resources
    hilog.info(DOMAIN, "testTag", "%{public}s", "Ability onWindowStageDestroy");
  }

  onForeground(): void {
    super.onForeground();
    // Ability has brought to foreground
    hilog.info(DOMAIN, "testTag", "%{public}s", "Ability onForeground");
  }

  onBackground(): void {
    super.onBackground();
    // Ability has back to background
    hilog.info(DOMAIN, "testTag", "%{public}s", "Ability onBackground");
  }
}
