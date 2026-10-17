import { hilog } from "@kit.PerformanceAnalysisKit";
import { DefaultXComponent } from "@ohos-rs/ability";
import testNapi from "libentry.so";

const DOMAIN = 0x0000;

@Entry
@Component
struct Index {
  @State message: string = "Hello World";

  private timer: number = -1;

  aboutToAppear(): void {
    this.timer = setInterval(() => testNapi.tickSdl(), 16);
  }

  aboutToDisappear(): void {
    if (this.timer >= 0) clearInterval(this.timer);
    this.timer = -1;
  }

  build() {
    Row() {
      Column() {
        Text(this.message)
          .fontSize($r("app.float.page_text_font_size"))
          .fontWeight(FontWeight.Bold)
          .onClick(() => {
            this.message = "Welcome";
            testNapi.startTextInput();
            hilog.info(DOMAIN, "testTag", "Test NAPI 2 + 3 = %{public}d", testNapi.add(2, 3));
          })
        DefaultXComponent({ moduleName: "entry" })
          .width("100%")
          .layoutWeight(1)
      }
      .height("100%")
      .width("100%")
    }.height("100%");
  }
}
