#include <iostream>
#include <fstream>
#include <chrono>
#include <filesystem>
#include <iomanip> 
#include <opencv2/opencv.hpp>

namespace fs = std::filesystem;

// Camera Intrinsics (use TUM RGB-D Dataset)
const double fx = 525.0;
const double fy = 525.0;
const double cx = 319.5;
const double cy = 239.5;

// Save trajectory to .ply
void saveTrajectoryPLY(const std::string& filename, const std::vector<cv::Point3d>& trajectory) {
    std::ofstream ply(filename);
    ply << "ply\nformat ascii 1.0\nelement vertex " << trajectory.size()
        << "\nproperty float x\nproperty float y\nproperty float z\nend_header\n";
    for (const auto& p : trajectory) {
        ply << p.x << " " << p.y << " " << p.z << "\n";
    }
    ply.close();
}

int main() {
    std::string image_folder = "rgbd_dataset_freiburg1_xyz/rgb/";
    std::string output_folder = "output/";
    fs::create_directories(output_folder);

    std::ofstream log_file(output_folder + "slam_output_log.txt");
    std::ofstream pose_file(output_folder + "camera_trajectory.txt");

    if (!log_file.is_open() || !pose_file.is_open()) {
        std::cerr << "Error: Cannot create output files." << std::endl;
        return -1;
    }

    std::vector<fs::path> image_files;
    for (const auto& entry : fs::directory_iterator(image_folder)) {
        if (entry.path().extension() == ".png")
            image_files.push_back(entry.path());
    }
    std::sort(image_files.begin(), image_files.end());

    cv::Ptr<cv::ORB> orb = cv::ORB::create(1000);
    cv::BFMatcher matcher(cv::NORM_HAMMING);

    cv::Mat pose = cv::Mat::eye(4, 4, CV_64F);
    cv::Mat prev_image, prev_desc;
    std::vector<cv::KeyPoint> prev_kps;
    std::vector<cv::Point3d> trajectory;

    double total_time = 0.0;
    int frame_count = 0;

    for (const auto& file : image_files) {
        cv::Mat image = cv::imread(file.string(), cv::IMREAD_COLOR);
        if (image.empty()) continue;

        auto start = std::chrono::high_resolution_clock::now();

        std::vector<cv::KeyPoint> kps;
        cv::Mat desc;
        orb->detectAndCompute(image, cv::noArray(), kps, desc);

        if (!prev_image.empty()) {
            std::vector<std::vector<cv::DMatch>> knn_matches;
            matcher.knnMatch(prev_desc, desc, knn_matches, 2);

            std::vector<cv::DMatch> good_matches;
            const float ratio_thresh = 0.75f;
            const float max_dist = 30.0f;

            for (const auto& m : knn_matches) {
                if (m.size() >= 2) {
                    const auto& best = m[0];
                    const auto& better = m[1];
                    if (best.distance < ratio_thresh * better.distance && best.distance < max_dist) {
                        good_matches.push_back(best);
                    }
                }
            }

            std::vector<cv::Point2f> pts1, pts2;
            for (const auto& m : good_matches) {
                pts1.push_back(prev_kps[m.queryIdx].pt);
                pts2.push_back(kps[m.trainIdx].pt);
            }

            std::vector<uchar> inliers_mask;
            cv::findFundamentalMat(pts1, pts2, cv::FM_RANSAC, 3.0, 0.99, inliers_mask);

            std::vector<cv::Point2f> inlier_pts2;
            for (size_t i = 0; i < inliers_mask.size(); i++) {
                if (inliers_mask[i]) {
                    inlier_pts2.push_back(pts2[i]);
                }
            }

            if (inlier_pts2.size() >= 8) {
                cv::Mat E = cv::findEssentialMat(pts1, pts2, fx, cv::Point2d(cx, cy));
                cv::Mat R, t;
                cv::recoverPose(E, pts1, pts2, R, t, fx, cv::Point2d(cx, cy));

                cv::Mat Rt = cv::Mat::eye(4, 4, CV_64F);
                R.copyTo(Rt(cv::Rect(0, 0, 3, 3)));
                t.copyTo(Rt(cv::Rect(3, 0, 1, 3)));
                pose = pose * Rt;
            }

            // Clean Visualization: Only draw inlier points
            cv::Mat img_clean = image.clone();
            for (const auto& p : inlier_pts2) {
                cv::circle(img_clean, p, 3, cv::Scalar(0, 255, 0), -1);
            }

            // Show live
            cv::imshow("SLAM Frame", img_clean);
            cv::waitKey(1);

            // Save output image
            if (!img_clean.empty() && !inlier_pts2.empty()) {
                std::ostringstream oss;
                oss << output_folder << "frame_" << std::setw(5) << std::setfill('0') << frame_count << ".png";
                if (!cv::imwrite(oss.str(), img_clean)) {
                    std::cerr << "Warning: Failed to save frame " << frame_count << std::endl;
                }
                cv::waitKey(10);
            }
        } else {
            cv::imshow("SLAM Frame", image);
            cv::waitKey(1);
        }

        double tx = pose.at<double>(0, 3);
        double ty = pose.at<double>(1, 3);
        double tz = pose.at<double>(2, 3);
        trajectory.push_back(cv::Point3d(tx, ty, tz));

        pose_file << frame_count << " " << tx << " " << ty << " " << tz << " 0 0 0 1" << std::endl;

        auto end = std::chrono::high_resolution_clock::now();
        total_time += std::chrono::duration<double>(end - start).count();

        log_file << "Frame " << frame_count << " processed." << std::endl;

        prev_image = image.clone();
        prev_kps = kps;
        prev_desc = desc.clone();
        frame_count++;
    }

    saveTrajectoryPLY(output_folder + "trajectory.ply", trajectory);

    double avg_fps = frame_count / total_time;
    log_file << "Total frames: " << frame_count
             << "\nTotal time: " << total_time << "s"
             << "\nAverage FPS: " << avg_fps << std::endl;

    log_file.close();
    pose_file.close();

    std::cout << "SLAM Finished! Output saved in: " << output_folder << std::endl;
    return 0;
}
