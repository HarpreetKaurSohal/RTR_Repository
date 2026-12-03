package com.example.window;

import android.content.Context;
import android.graphics.Color;
import android.view.Gravity;
import androidx.appcompat.widget.AppCompatTextView;

public class MyTextView extends AppCompatTextView
{
    public MyTextView(Context context) {
        super(context);
        setTextColor(Color.rgb(0,255,0));
        setTextSize(60);
        setGravity(Gravity.CENTER);
        setText("Hello World!");
    }
}