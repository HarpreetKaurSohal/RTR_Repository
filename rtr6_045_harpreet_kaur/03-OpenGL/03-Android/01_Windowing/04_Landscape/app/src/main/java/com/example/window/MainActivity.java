package com.example.window;

import android.os.Bundle;
import android.graphics.Color;
import androidx.appcompat.app.AppCompatActivity;
//packages for fullscreen
import androidx.core.view.WindowCompat;
import androidx.core.view.WindowInsetsControllerCompat;
import androidx.core.view.WindowInsetsCompat;
//orientation related package
import android.content.pm.ActivityInfo;

public class MainActivity extends AppCompatActivity
{
    @Override
    protected void onCreate(Bundle savedInstanceState)
    {
        super.onCreate(savedInstanceState);
        //force landscape orientation
        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE);
        // fullscreen
        // hide action bar
        getSupportActionBar().hide();
        //tell the android system to expand edge to edge on phone
        WindowCompat.setDecorFitsSystemWindows(getWindow(), false);
        //get window insets controller
        WindowInsetsControllerCompat windowInsetsControllerCompat = WindowCompat.getInsetsController(getWindow(), getWindow().getDecorView());
        //now use inset controller to hide remaining bar and insets
        windowInsetsControllerCompat.hide(WindowInsetsCompat.Type.systemBars() | WindowInsetsCompat.Type.ime());

        getWindow().getDecorView().setBackgroundColor(Color.BLACK);
        MyTextView myTextView = new MyTextView(this);

        setContentView(myTextView);
    }
}