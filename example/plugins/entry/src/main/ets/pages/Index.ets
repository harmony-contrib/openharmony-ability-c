import { hilog } from "@kit.PerformanceAnalysisKit";
import { DefaultXComponent } from "@ohos-rs/ability";
import { MenuBarComponent } from "@ohos-rs/ability-plugin-menu";
import testNapi from "libentry.so";
const DOMAIN = 0x0000;
@Entry
@Component
struct Index {
  @State message: string = "Hello World";
  @State results: string = "Click Hello World to run C plugin checks";
  private timer: number = -1;
  aboutToAppear(): void {
    this.timer = setInterval(() => {
      this.results = testNapi.readResults();
    }, 250);
  }
  aboutToDisappear(): void {
    if (this.timer >= 0) clearInterval(this.timer);
  }
  build() {
    Row() {
      Column() {
        Text(this.message)
          .fontSize($r("app.float.page_text_font_size"))
          .fontWeight(FontWeight.Bold)
          .onClick(() => {
            this.message = "Welcome";
            hilog.info(DOMAIN, "testTag", "Test NAPI 2 + 3 = %{public}d", testNapi.add(2, 3));
            testNapi.runChecks();
            setTimeout(() => testNapi.checkWebview(), 2000);
          })
        MenuBarComponent({ windowId: 0 })
        Text(this.results)
          .fontSize(12)
          .width("100%")
          .height(240)
        DefaultXComponent({ moduleName: "entry" })
          .width("100%")
          .layoutWeight(1)
      }
      .height("100%")
      .width("100%")
    }.height("100%");
  }
}
