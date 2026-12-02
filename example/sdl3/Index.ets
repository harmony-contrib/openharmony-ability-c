// SPDX-License-Identifier: MIT OR Apache-2.0
import { DefaultXComponent } from "@ohos-rs/ability";
import { getSdlStats } from "libsdl3_example.so";

@Entry
@Component
struct Index {
  @State mounted: boolean = true;
  @State compact: boolean = false;
  @State status: string = "等待原生画布…";
  private timer: number = -1;
  private previousFrames: number = 0;

  aboutToAppear(): void {
    this.timer = setInterval(() => {
      const stats = getSdlStats();
      const fps = stats.frames - this.previousFrames;
      this.previousFrames = stats.frames;
      this.status =
        `${stats.width} × ${stats.height} · ${fps} FPS · 输入 ${stats.interactions}` +
        ` · ${stats.paused ? "已暂停" : "动画中"} · 错误 ${stats.failures}`;
    }, 1000);
  }

  aboutToDisappear(): void {
    clearInterval(this.timer);
  }

  build() {
    Column({ space: 16 }) {
      Column({ space: 6 }) {
        Text("SDL3 × Ability C")
          .fontSize(28)
          .fontWeight(FontWeight.Bold)
          .fontColor("#E8F0FF")
        Text("官方 3.4.18 · 软件渲染接入")
          .fontSize(14)
          .fontColor("#8CA2BF")
      }
      .alignItems(HorizontalAlign.Start)
      .width("100%")
      if (this.mounted) {
        DefaultXComponent({ moduleName: "sdl3_example" })
          .width("100%")
          .height(this.compact ? 260 : 380);
      } else {
        Text("画布已卸载，再次挂载可继续绘制")
          .height(this.compact ? 260 : 380)
          .fontColor("#8CA2BF");
      }
      Text(this.status)
        .fontSize(12)
        .fontColor("#8CA2BF")
        .width("100%")
      Text("点击画布暂停 / 继续，拖动移动十字光标。键盘空格也可切换暂停。")
        .fontSize(14)
        .fontColor("#E8F0FF")
        .width("100%")
      Row({ space: 12 }) {
        Button(this.mounted ? "卸载画布" : "挂载画布")
          .onClick(() => {
            this.mounted = !this.mounted;
          })
        Button("切换尺寸")
          .onClick(() => {
            this.compact = !this.compact;
          })
      }
    }
    .padding(20)
    .width("100%")
    .height("100%")
    .alignItems(HorizontalAlign.Start)
    .backgroundColor("#0C1220");
  }
}
