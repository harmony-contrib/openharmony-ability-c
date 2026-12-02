// SPDX-License-Identifier: MIT OR Apache-2.0
import { DefaultXComponent } from "@ohos-rs/ability";
import hilog from "@ohos.hilog";
import {
  demoPluginString,
  demoPluginBytes,
  demoPluginLogin,
  demoPluginSyncContext,
  demoPluginSyncFromWorker,
  demoResourceManagerReady,
  demoResourceRawDirCount,
  createDemoWebview,
  evaluateDemoWebviewScript,
} from "libdemo_native.so";

@Entry
@Component
struct Index {
  @State mounted: boolean = true;
  @State status: string = "C smoke starting";
  aboutToAppear(): void {
    setTimeout(() => {
      this.runSmoke();
    }, 1500);
  }
  report(message: string): void {
    this.status = message;
    hilog.info(0xd002702, "CSmoke", "%{public}s", message);
  }
  async runSmoke(): Promise<void> {
    try {
      this.report("echo=" + (await demoPluginString()));
      const bytes = await demoPluginBytes();
      this.report("bytes=" + bytes.join(","));
      this.report("sync=" + demoPluginSyncContext());
      this.report("worker=" + (await demoPluginSyncFromWorker()));
      this.report("resource=" + demoResourceManagerReady() + ",count=" + demoResourceRawDirCount());
      this.report("login=" + (await demoPluginLogin()));
      await createDemoWebview();
      setTimeout(() => {
        this.loadedSmoke();
      }, 1200);
    } catch (error) {
      this.report("FAILED " + String(error));
    }
  }
  async loadedSmoke(): Promise<void> {
    try {
      const title = await evaluateDemoWebviewScript();
      if (!title.includes("run javascript demo")) throw new Error("custom scheme did not load");
      this.report("webview=" + title);
      this.mounted = false;
      setTimeout(() => {
        this.detachedSmoke();
      }, 400);
    } catch (error) {
      this.report("FAILED " + String(error));
    }
  }
  async detachedSmoke(): Promise<void> {
    try {
      this.report("detached-echo=" + (await demoPluginString()));
      this.mounted = true;
      setTimeout(() => {
        this.remountedSmoke();
      }, 800);
    } catch (error) {
      this.report("FAILED detach " + String(error));
    }
  }
  async remountedSmoke(): Promise<void> {
    try {
      this.report("remounted-login=" + (await demoPluginLogin()));
      await createDemoWebview();
      setTimeout(() => {
        this.loadedRemountedSmoke();
      }, 1200);
    } catch (error) {
      this.report("FAILED remount " + String(error));
    }
  }
  async loadedRemountedSmoke(): Promise<void> {
    try {
      const title = await evaluateDemoWebviewScript();
      if (!title.includes("run javascript demo")) throw new Error("remounted scheme did not load");
      this.report("remounted-webview=" + title);
      this.report("C_SMOKE_COMPLETE");
    } catch (error) {
      this.report("FAILED remount " + String(error));
    }
  }
  build() {
    Column() {
      Text(this.status)
      if (this.mounted) {
        DefaultXComponent({ moduleName: "demo_native" }).width("100%").height(400);
      }
    }
    .width("100%")
    .height("100%");
  }
}
