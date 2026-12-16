#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include <rclcpp/qos.hpp>
#include <rclcpp/serialized_message.hpp>

// Forward declare these so we don't need any detail headers, which are not installed.
namespace eprosima::fastdds::dds
{
    class DataWriter;
    class Topic;
}

namespace sfg_fastdds_bridge::detail
{
    class ParticipantHandle;
}

namespace sfg_fastdds_bridge
{
    /// @brief Fast DDS publisher that writes already serialized ROS messages, independent of the active RMW.
    ///
    /// There is no type checking: publishing bytes that do not match the given type only shows up as garbage on the
    /// receiving side.
    class GenericPublisher
    {
    public:
        /// @param topic_name The fully qualified ROS topic name.
        /// @param topic_type The ROS topic type.
        /// @param qos The QoS profile.
        /// @param domain_id The DDS domain ID. Defaults to the value of ROS_DOMAIN_ID, or 0 if that is unset or empty.
        /// @throws std::invalid_argument If the topic name or type is invalid, or the topic already exists with another type.
        /// @throws std::runtime_error If a DDS entity cannot be created.
        GenericPublisher(
            const std::string &topic_name,
            const std::string &topic_type,
            const rclcpp::QoS &qos = rclcpp::SystemDefaultsQoS(),
            std::optional<std::uint32_t> domain_id = std::nullopt);

        /// @brief Writes a serialized message.
        /// @param message The serialized message, including the encapsulation header, as produced by rclcpp::Serialization.
        /// @return Whether the message was written.
        bool publish(const rclcpp::SerializedMessage &message);

    private:
        // Declaration order matters for correct destruction.
        std::shared_ptr<detail::ParticipantHandle> m_participant;
        std::shared_ptr<eprosima::fastdds::dds::Topic> m_topic;
        std::unique_ptr<eprosima::fastdds::dds::DataWriter, std::function<void(eprosima::fastdds::dds::DataWriter *)>> m_writer;
    };
}
