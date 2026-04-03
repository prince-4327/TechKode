package com.techkode;

public class Engine {
    private final String appName;

    public Engine(String appName) {
        this.appName = appName;
    }

    public String bootMessage() {
        return "[Java Binding] Booting " + appName;
    }
}
