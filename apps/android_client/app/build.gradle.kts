plugins { id("com.android.application"); id("org.jetbrains.kotlin.android") }
android { namespace="com.rae.controller"; compileSdk=34; defaultConfig { applicationId="com.rae.controller"; minSdk=26; targetSdk=34; versionCode=1; versionName="1.0" } }
dependencies { implementation("androidx.core:core-ktx:1.12.0"); implementation("androidx.lifecycle:lifecycle-viewmodel-ktx:2.6.2"); implementation("com.squareup.retrofit2:retrofit:2.9.0") }
