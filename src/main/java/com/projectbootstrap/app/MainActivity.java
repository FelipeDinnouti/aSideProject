package com.projectbootstrap.app;

import android.app.NativeActivity;

public class MainActivity extends NativeActivity {
    static {
        System.loadLibrary("game");
    }
}
