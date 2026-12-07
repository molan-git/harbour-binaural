import QtQuick 2.0
import Sailfish.Silica 1.0

/*
 * Base page for the fullscreen info pages. Provides the page
 * shell in all orientations; each info page adds its own
 * background, SilicaFlickable content and dismiss button on
 * top of this.
 */
Page {
    allowedOrientations: Orientation.All
}
