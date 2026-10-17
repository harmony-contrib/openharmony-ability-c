import { AbilityConstant, ConfigurationConstant, Want } from "@kit.AbilityKit";
import { hilog } from "@kit.PerformanceAnalysisKit";
import { window } from "@kit.ArkUI";
import { LazyPlugin, NativeAbility } from "@ohos-rs/ability";
import { AccessibilityPlugin } from "@ohos-rs/ability-plugin-accessibility";
import { AccountPlugin } from "@ohos-rs/ability-plugin-account";
import { AppControlPlugin } from "@ohos-rs/ability-plugin-app-control";
import { AutostartPlugin } from "@ohos-rs/ability-plugin-autostart";
import { ClipboardPlugin } from "@ohos-rs/ability-plugin-clipboard";
import { DeepLinkPlugin } from "@ohos-rs/ability-plugin-deep-link";
import { FaultInjectionPlugin } from "@ohos-rs/ability-plugin-fault-injection";
import { FilesPlugin } from "@ohos-rs/ability-plugin-files";
import { GlobalShortcutPlugin } from "@ohos-rs/ability-plugin-global-shortcut";
import { MenuPlugin } from "@ohos-rs/ability-plugin-menu";
import { NotificationPlugin } from "@ohos-rs/ability-plugin-notification";
import { PermissionPlugin } from "@ohos-rs/ability-plugin-permission";
import { ProcessPlugin } from "@ohos-rs/ability-plugin-process";
import { ResourcePlugin } from "@ohos-rs/ability-plugin-resource";
import { StatusbarPlugin } from "@ohos-rs/ability-plugin-statusbar";
import { SystemStatePlugin } from "@ohos-rs/ability-plugin-system-state";
import { UpdaterPlugin } from "@ohos-rs/ability-plugin-updater";
import { UrlPlugin } from "@ohos-rs/ability-plugin-url";
import { WebviewPlugin } from "@ohos-rs/ability-plugin-webview";
import { WindowPlugin } from "@ohos-rs/ability-plugin-window";
const DOMAIN = 0x0000;
export default class EntryAbility extends NativeAbility {
  public moduleName: string = "entry";
  public defaultPage: boolean = false;
  public bridgePlugins = [
    new LazyPlugin(() => new AccessibilityPlugin()),
    new LazyPlugin(() => new AccountPlugin()),
    new LazyPlugin(() => new AppControlPlugin()),
    new LazyPlugin(() => new AutostartPlugin()),
    new LazyPlugin(
      () => new ClipboardPlugin({ metadataMimeType: "application/x-ability-plugins" }),
    ),
    new LazyPlugin(() => new DeepLinkPlugin()),
    new LazyPlugin(() => new FaultInjectionPlugin()),
    new LazyPlugin(() => new FilesPlugin()),
    new LazyPlugin(() => new GlobalShortcutPlugin()),
    new LazyPlugin(() => new MenuPlugin()),
    new LazyPlugin(() => new NotificationPlugin({ scheme: "abilityplugins" })),
    new LazyPlugin(() => new PermissionPlugin()),
    new LazyPlugin(() => new ProcessPlugin()),
    new LazyPlugin(() => new ResourcePlugin()),
    new LazyPlugin(() => new StatusbarPlugin()),
    new LazyPlugin(() => new SystemStatePlugin()),
    new LazyPlugin(() => new UpdaterPlugin()),
    new LazyPlugin(() => new UrlPlugin()),
    new LazyPlugin(() => new WebviewPlugin()),
    new LazyPlugin(() => new WindowPlugin()),
  ];
  onCreate(want: Want, launchParam: AbilityConstant.LaunchParam): void {
    super.onCreate(want, launchParam);
    hilog.info(DOMAIN, "testTag", "%{public}s", "Ability onCreate");
  }
  async onDestroy(): Promise<void> {
    await super.onDestroy();
  }
  protected override async loadWindowStageContent(windowStage: window.WindowStage): Promise<void> {
    await windowStage.loadContent("pages/Index");
    this.context
      .getApplicationContext()
      .setColorMode(ConfigurationConstant.ColorMode.COLOR_MODE_NOT_SET);
  }
  onWindowStageDestroy(): void {
    super.onWindowStageDestroy();
  }
  onForeground(): void {
    super.onForeground();
  }
  onBackground(): void {
    super.onBackground();
  }
}
