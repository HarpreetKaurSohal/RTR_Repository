package com.example.window;

import android.content.Context;
import android.graphics.Color;
import android.view.Gravity;
import androidx.appcompat.widget.AppCompatTextView;
//events related packages
import android.view.MotionEvent; import android.view.GestureDetector;
import android.view.GestureDetector.OnGestureListener;
import android.view.GestureDetector.OnDoubleTapListener;
  
public class MyTextView extends AppCompatTextView implements OnGestureListener, OnDoubleTapListener
{
    private GestureDetector gestureDetector;
    public MyTextView(Context context) {
        super(context);
        setTextColor(Color.rgb(0,255,0));
        setTextSize(60);
        setGravity(Gravity.CENTER);
        setText("Hello World!");

        //get gesture detector
        gestureDetector = new GestureDetector(context, this, null, false);
        //set this class as double tap listener
        gestureDetector.setOnDoubleTapListener(this);
    }

    //implement one method from view
        @Override
        public boolean onTouchEvent(MotionEvent e) {
            //code
            if(!gestureDetector.onTouchEvent(e)) 
                super.onTouchEvent(e);
            return true;
        }
        
        //3 methods from on double tap listener
        @Override
        public boolean onDoubleTap(MotionEvent e) {
            //code
            setText("Double Tap");
            return true;
        }
         @Override
        public boolean onDoubleTapEvent(MotionEvent e) {
            //code
            return true;
        }
         @Override
         public boolean onSingleTapConfirmed(MotionEvent e) {
            //code
            setText("Single Tap");
            return true;
        }

        //6 methods from onGestureListener
         @Override
        public boolean onDown(MotionEvent e) {
            //code
            return true;
        }
         @Override
        public boolean onFling(MotionEvent e1, MotionEvent e2, float velocityX, float velocityY) {
            //code
            return true;
        }
         @Override
        public void onLongPress(MotionEvent e) {
            //code
            setText("Long press");
        }
         @Override
        public boolean onScroll(MotionEvent e1, MotionEvent e2, float distanceX, float distanceY) {
            //code
            setText("Scroll");
            return true;
        }
        @Override
        public void onShowPress(MotionEvent e) {
            //code
        }
        @Override
        public boolean onSingleTapUp(MotionEvent e) {
            //code
            return true;
        }
}